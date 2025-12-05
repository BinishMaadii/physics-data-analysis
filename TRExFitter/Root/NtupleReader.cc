#include "TRExFitter/NtupleReader.h"

#include "TRExFitter/Common.h"
#include "TRExFitter/Region.h"
#include "TRExFitter/ShapeFactor.h"
#include "TRExFitter/SystematicHist.h"
#include "TRExFitter/StatusLogbook.h"
#include "TRExFitter/TRExFit.h"

#include "TChain.h"
#include "TFile.h"
#include "TROOT.h"

NtupleReader::NtupleReader(TRExFit* fitter) :
    fFitter(fitter)
{
}

NtupleReader::~NtupleReader() {
}

TH1D* NtupleReader::GetHistogram(Region* region, Sample* sample, Systematic* syst, const bool isUpSyst, const bool isSubtract){


    std::string variable                   = fFitter->Variable(       region, sample);
    std::string fullSelection              = fFitter->FullSelection(  region, sample);
    std::string fullMCweight               = fFitter->FullWeight(     region, sample, syst, isUpSyst);
    std::vector<std::string> fullPaths     = fFitter->FullNtuplePaths(region, sample, syst, isUpSyst);

    /*
        Handle reading of friend trees/ ntuples
    */
    std::vector<std::string> friendPaths;
    if (sample->fUseFriend){
        friendPaths   = fFitter->FullNtuplePaths(region, sample, syst, isUpSyst, false,true); // isSubtract=False, isFriend=True
    }

    /*
        Handle reading of Subtraction histograms (replace sample's nominal paths with subtracted paths)
    */
    if (isSubtract){
        fullPaths =  fFitter->FullNtuplePaths(region,sample,syst,isUpSyst,true,false); // isSubtract=False, isFriend=False
        if (sample->fUseFriend){
            friendPaths = fFitter->FullNtuplePaths(region,sample,syst,isUpSyst,true,true); // isSubtract=True, isFriend=True
        }
    }

    /*
        Safety, hen there is no firendPaths ensure friendPaths vector
        as long as the FullPaths vector, but filled with empties
    */
    if(friendPaths.size() == 0) {
        for (unsigned int i=0; i < fullPaths.size(); i++){
            friendPaths.push_back("");
        }
    }

    std::string forWhat("for:");

    forWhat += " Region: " + region->fName;
    forWhat += " Sample: " + sample->fName;
    if (syst != nullptr){
        forWhat += " Systematic: " + syst->fName;
        if (isUpSyst) forWhat += " Up variation";
    }
    if (isSubtract){
        forWhat += " in Subtraction paths";
    }
    if (fullPaths.size() != friendPaths.size()) {
        WriteErrorStatus("NtupleReader::GetHistogram","Sizes of paths and friend paths do not match for " + forWhat);
        exit(EXIT_FAILURE);
    }

    /*
        Read the Histograms from all paths and combine them
    */
    TH1D* histogram = nullptr;
    std::string histoName;
    if (syst == nullptr)    histoName = "h_"+region->fName+"_"+sample->fName;
    else{
        if (isUpSyst)   histoName = "h_"+region->fName+"_"+sample->fName+"_"+syst->fName+"_Up";
        else    histoName = "h_"+region->fName+"_"+sample->fName+"_"+syst->fName+"_Down";
    }

    for(unsigned int i_path = 0; i_path < fullPaths.size(); i_path++){
        TH1D* hpath = nullptr;

        if(region->fHistoBins.size() > 0){
            hpath = Common::HistFromNtupleBinArr(   fullPaths[i_path],
                                                    friendPaths[i_path],
                                                    variable,
                                                    region->fHistoNBinsRebin,
                                                    &(region->fHistoBins[0]),
                                                    fullSelection,
                                                    fullMCweight,
                                                    fFitter->fAddAliases,
                                                    fFitter->fDebugNev);
        }
        else{
            hpath = Common::HistFromNtuple( fullPaths[i_path],
                                            friendPaths[i_path],
                                            variable,
                                            region->GetNbins(),
                                            region->fXmin,
                                            region->fXmax,
                                            fullSelection,
                                            fullMCweight,
                                            fFitter->fAddAliases,
                                            fFitter->fDebugNev);
            //Pre-processing of histograms (rebinning, lumi scaling)
            if(region->fHistoNBinsRebin != -1){
                hpath->Rebin(region->fHistoNBinsRebin);
            }
        }

        /* Scaling of MC if NormalizedByTheory */
        if( sample->fNormalizedByTheory &&
            sample->fType!=Sample::SampleType::DATA &&
            sample->fType!=Sample::SampleType::BOOTSTRAPDATA
            ){
                hpath -> Scale(fFitter->fLumi);
            }

        /* Apply luminosity scalings */
        if (sample->fLumiScales.size() > i_path){
            hpath -> Scale(sample->fLumiScales[i_path]);
        }
        else if (sample->fLumiScales.size()==1){
            hpath -> Scale(sample->fLumiScales[0]);
        }

        /* Add Up! */
        if(i_path==0)   histogram = static_cast<TH1D*>(hpath->Clone(histoName.c_str()));
        else    histogram->Add(hpath);

        /* Clean up histogram from the individual path */
        delete hpath;
    } /* End of loop over paths */

    // Leave here if histogram is null, no need to do EFT manipulation
    if (histogram == nullptr){
        WriteWarningStatus("NtupleReader::GetHistogram"," Report this. Could not build histogram for " + forWhat);
        if (syst == nullptr)    return histogram;
        else    histogram = static_cast<TH1D*>(region->GetSampleHist(sample->fName )->fHist.get());
    }

    // EFT Manipulation - Need to find EFT samples and zero out all bins except the one of interest
    if( sample->fType==Sample::SampleType::SIGNAL &&
        sample->fEFTSMReference != "NONE" &&
        sample->fEFTSMReference != ""){

        WriteDebugStatus("NtupleReader::ReadNtuples", "Found EFT SM Reference" + sample->fName);

        for(int ib=0; ib<region->GetNbins(); ++ib){
            std::string ending = TString::Format("_%s_bin%d", region->fName.c_str(),ib).Data();

            WriteDebugStatus("NtupleReader::ReadNtuples", Form("Checking %s",ending.c_str()));

            if (    sample->fName.length() >= ending.length() &&
                    sample->fName.compare(sample->fName.length() - ending.length(), ending.length(), ending) == 0
                ){
               WriteDebugStatus("NtupleReader::ReadNtuples", Form("Sample %s - Keep this bin", sample->fName.c_str()));
            }
            else {
                WriteDebugStatus("NtupleReader::ReadNtuples", Form("Sample %s - Delete this bin", sample->fName.c_str()));
                histogram->SetBinContent(ib+1,0.);
            }
        }
    }
    return histogram;
}

void NtupleReader::ReadNtuples(){
    WriteInfoStatus("NtupleReader::ReadNtuples", "-------------------------------------------");
    WriteInfoStatus("NtupleReader::ReadNtuples", "Reading ntuples...");
    WriteInfoStatus("NtupleReader::ReadNtuples", "-------------------------------------------");
    //
    // Import custom functions from .C files
    //
    for(const auto& path : fFitter->fCustomIncludePaths){
        WriteInfoStatus("NtupleReader::ReadNtuples", "  Adding include path " + path + " ...");
        gROOT->ProcessLineSync((".include "+path).c_str());
    }
    for(const auto& file : fFitter->fCustomFunctions){
        WriteInfoStatus("NtupleReader::ReadNtuples", "  Loading function from " + file + " ...");
        gROOT->ProcessLineSync((".L "+file+"+").c_str());
    }
    for(const auto& line : fFitter->fCustomFunctionsExecutes){
        WriteInfoStatus("NtupleReader::ReadNtuples", "  Executing function line: " + line + " ...");
        gROOT->ProcessLine(line.c_str());
    }
    //
    // Loop on regions
    //
    int ChannelIdx = 0;
    for(auto& region: fFitter->fRegions) {

        WriteInfoStatus("NtupleReader::ReadNtuples", "  Reading region " + region->fName + " ...");

        if (TRExFitter::SPLITHISTOFILES) {
            // Check if the input directory has been found before writing to it, avoid a segfault
            if(!fFitter->fFiles.at(ChannelIdx)) {
                WriteErrorStatus("NTupleReader::ReadNtuples", "Input Histograms folder is not found. If you specify InputFolder in Job block, check the directory exist");
                exit(EXIT_FAILURE);
            }
            fFitter->fFiles.at(ChannelIdx)->cd();
        } else {
            if (fFitter->fFiles.empty() || !fFitter->fFiles.at(0)) {
                WriteErrorStatus("NTupleReader::ReadNtuples", "Input Histograms folder is not found. If you specify InputFolder in Job block, check the directory exist");
                exit(EXIT_FAILURE);
            }
            fFitter->fFiles.at(0)->cd();
        }

        //
        if(region->fBinTransfo != "") fFitter->ComputeBinning(ChannelIdx);
        if(region->fCorrVar1 != ""){
            if(region->fCorrVar2 == ""){
                WriteWarningStatus("NtupleReader::ReadNtuples", "Only first correlation variable defined, do not read region : " + region->fName);
                continue;
            }
            WriteDebugStatus("NtupleReader::ReadNtuples", "calling the function 'DefineVariable(ChannelIdx)'");
            DefineVariable(ChannelIdx);
        }
        else if(region->fCorrVar2 != ""){
            WriteWarningStatus("NtupleReader::ReadNtuples", "Only second correlation variable defined, do not read region : " + region->fName);
            continue;
        }
        //
        // Loop on samples
        //
        for(auto& sample: fFitter->fSamples) {

            //
            // skip sample if it shouldn't be in current region
            //
            if( Common::FindInStringVector(sample->fRegions,region->fName)<0 ) continue;
            //
            WriteInfoStatus("NtupleReader::ReadNtuples","    Reading sample " + sample->fName);
            //
            /*  Read nominal histogram */
            TH1D* hNom = GetHistogram(region.get(), sample.get(), nullptr, true, false); // last arg irrelevant if syst = nullptr
            // cppcheck-suppress constVariablePointer
            TH1* h_orig = static_cast<TH1*>(hNom->Clone( Form("%s_orig",hNom->GetName()) )); // _orig before smoothing/symmetrising

            // Save histogram into TREx object (SampleHist)
            std::shared_ptr<SampleHist> sh = region->SetSampleHist( sample.get(), hNom);
            // From now on sh->fHist can be used to get nominal histogram
            sh->fHist_orig.reset(h_orig);
            sh->fHist_orig->SetName( Form("%s_orig", sh->fHist->GetName()) ); // fix the name


            /* Add NormFactors */
            for(const auto& inorm : sample->fNormFactors) {
                //
                // skip NF if it shouldn't be in current region
                //
                if(inorm->fRegions.size()>0 && Common::FindInStringVector(inorm->fRegions, region->fName)<0  ) continue;
                if(inorm->fExclude.size()>0 && Common::FindInStringVector(inorm->fExclude, region->fName)>=0 ) continue;
                //
                WriteDebugStatus("NtupleReader::ReadNtuples", "Adding NormFactor " + inorm->fName);
                //
                sh->AddNormFactor(inorm);
            }

            /* Add ShapeFactors */
            for(const auto& ishape : sample->fShapeFactors) {
                //
                // skip ShapeFactor if it shouldn't be in current region
                //
                if(ishape->fRegions.size()>0 && Common::FindInStringVector(ishape->fRegions, region->fName)<0  ) continue;
                if(ishape->fExclude.size()>0 && Common::FindInStringVector(ishape->fExclude, region->fName)>=0 ) continue;
                //
                WriteDebugStatus("NtupleReader::ReadNtuples", "Adding ShapeFactor " + ishape->fName);
                //
                sh->AddShapeFactor(ishape);
            }

            /*
                Build systematic histograms
            */


            for(const auto& syst_shared_ptr :sample->fSystematics) {

                Systematic* syst = syst_shared_ptr.get();

                //
                // skip Systemtic if it shouldn't be in current region/sample
                //
                if( syst->fRegions.size()>0 && Common::FindInStringVector(syst->fRegions, region->fName)<0  ) continue;
                if( syst->fExclude.size()>0 && Common::FindInStringVector(syst->fExclude, region->fName)>=0 ) continue;
                if( syst->fExcludeRegionSample.size()>0 &&
                    Common::FindInStringVectorOfVectors(syst->fExcludeRegionSample, region->fName, sample->fName)>=0 ) continue;

                //
                WriteDebugStatus("NtupleReader::ReadNtuples","    Reading systematic " + syst->fName);
                //


                /* Handle OVERALL systematics */
                if(syst->fType==Systematic::OVERALL){

                    std::shared_ptr<SystematicHist> SystHisto = region->GetSampleHist(sample->fName)->AddOverallSyst(syst->fName,syst->fStoredName,syst->fOverallUp,syst->fOverallDown);
                    SystHisto->fSystematic = syst_shared_ptr;

                    /* Apply scaling of systematic (make them larger/smaller) */
                    SystHisto->fScaleUp    = syst->fScaleUp;
                    if(syst->fScaleUpRegions.size()!=0)
                        if(syst->fScaleUpRegions[region->fName]!=0)
                            SystHisto->fScaleUp *= syst->fScaleUpRegions[region->fName];

                    SystHisto->fScaleDown = syst->fScaleDown;
                    if(syst->fScaleDownRegions.size()!=0)
                        if(syst->fScaleDownRegions[region->fName]!=0)
                            SystHisto->fScaleDown *= syst->fScaleDownRegions[region->fName];
                    // Move on to next syst, no more processing
                    continue;
                }

                /* Handle MCStats (gammas) */
                if(syst->fType == Systematic::STAT){
                    std::shared_ptr<SystematicHist> SystHisto = region->GetSampleHist(sample->fName)->AddStatSyst(syst->fName,syst->fStoredName,syst->fBins[0]);
                    SystHisto->fSystematic = syst_shared_ptr;
                    // Move on to next syst, no more processing
                    continue;
                }

                /*
                    Now we process other types of systematics that need to read new samples/trees/branches
                    i.e. Histogram systematics, they have an up and a down variation defined
                */

                // Do a check on existence of reference sample in config for a syst if needed
                if(syst->fReferenceSample!="") {
                    // If reference sample not parsed from config, break
                    if( fFitter->GetSample(syst->fReferenceSample) == nullptr ){
                        WriteErrorStatus("NtupleReader::ReadNtuples", "Reference sample: " + syst->fReferenceSample + " is not defined for region: " + region->fName + ".");
                        WriteErrorStatus("NtupleReader::ReadNtuples", "This probably means that you run over a specific sample, you need to run over the reference sample as well.");
                        WriteErrorStatus("NtupleReader::ReadNtuples", "Ignoring SeparateSample setting.");
                        exit(EXIT_FAILURE);
                    }
                    // If reference sample parsed but its histogram has not been built, break (ordering issue)
                    else if ( region->GetSampleHist(syst->fReferenceSample) ==nullptr ){
                        WriteErrorStatus("NtupleReader::ReadNtuples", "Histogram of reference sample: " + syst->fReferenceSample + " is not built for region: " + region->fName + ".");
                        WriteErrorStatus("NtupleReader::ReadNtuples", "Make sure you define non-GHOST reference samples BEFORE the sample using them for systematics.");
                        exit(EXIT_FAILURE);
                    }
                    else {
                        //sample = fFitter->GetSample(syst->fReferenceSample);
                    }
                }


                TH1D* hUp = nullptr;
                TH1D* hDown = nullptr;

                /* If systematic is a DUMMY */
                if(Common::FindInStringVector(syst->fDummyForSamples, sample->fName)>=0){
                    //
                    WriteInfoStatus("NtupleReader::ReadNtuples", "Systematic " +
                                    syst->fName + " set as dummy for sample " +
                                    sample->fName + " in region " + region->fName);
                    //

                    hUp   = static_cast<TH1D*>(sh->fHist->Clone());
                    hDown = static_cast<TH1D*>(sh->fHist->Clone());
                    std::shared_ptr<SystematicHist> SystHisto = sh->AddHistoSyst(syst->fName, syst->fStoredName, hUp, hDown);
                    SystHisto->fSystematic = syst_shared_ptr;

                    /* Apply scaling of systematic (make them larger/smaller) */
                    SystHisto->fScaleUp = syst->fScaleUp;
                    if(syst->fScaleUpRegions.size()!=0)
                        if(syst->fScaleUpRegions[region->fName]!=0)
                            SystHisto->fScaleUp *= syst->fScaleUpRegions[region->fName];

                    SystHisto->fScaleDown = syst->fScaleDown;
                    if(syst->fScaleDownRegions.size()!=0)
                        if(syst->fScaleDownRegions[region->fName]!=0)
                            SystHisto->fScaleDown *= syst->fScaleDownRegions[region->fName];
                    // Move on to next syst, no more processing
                    continue;
                }

                /* If systematic is a not DUMMY, process up and down variations */

                std::vector<std::string> variations = {"Up", "Down"};
                std::vector<TH1D*> VarHistos; // vector to store up and down histograms

                for (const auto& variation: variations){
                    bool VarIsUp   = (variation == "Up");
                    bool hasVar;
                    if (VarIsUp)    hasVar = syst->fHasUpVariation;
                    else            hasVar = syst->fHasDownVariation;

                    TH1D* hVar(nullptr);

                    if (!hasVar) {
                        hVar   = static_cast<TH1D*>(region->GetSampleHist(sample->fName )->fHist.get());
                        WriteDebugStatus("NtupleReader::ReadNtuples", "  Syst " + syst->fName + " has no " + variation + " variation defined. Will use nominal for now.");
                        VarHistos.push_back(hVar);
                        continue;
                    }

                    hVar = GetHistogram(region.get(), sample.get(), syst, VarIsUp, false);

                    /*
                        Handle variation subtraction e.g. for JER
                    */
                    std::vector<std::string> NtuplePathsVarSubtractSample;
                    std::vector<std::string> NtupleFilesVarSubtractSample;
                    std::vector<std::string> NtupleNamesVarSubtractSample;
                    std::string NtupleFileSufVarSubtractSample;
                    std::string NtupleNameSufVarSubtractSample;


                    if (variation == "Up"){
                        NtuplePathsVarSubtractSample = syst->fNtuplePathsUpSubtractSample;
                        NtupleFilesVarSubtractSample = syst->fNtupleFilesUpSubtractSample;
                        NtupleNamesVarSubtractSample = syst->fNtupleNamesUpSubtractSample;
                        NtupleFileSufVarSubtractSample = syst->fNtupleFileSufUpSubtractSample;
                        NtupleNameSufVarSubtractSample = syst->fNtupleNameSufUpSubtractSample;
                    }
                    else{
                        NtuplePathsVarSubtractSample = syst->fNtuplePathsDownSubtractSample;
                        NtupleFilesVarSubtractSample = syst->fNtupleFilesDownSubtractSample;
                        NtupleNamesVarSubtractSample = syst->fNtupleNamesDownSubtractSample;
                        NtupleFileSufVarSubtractSample = syst->fNtupleFileSufDownSubtractSample;
                        NtupleNameSufVarSubtractSample = syst->fNtupleNameSufDownSubtractSample;
                    }

                    const bool VarSubtract   = ( !NtuplePathsVarSubtractSample.empty() ||
                                                 !NtupleFilesVarSubtractSample.empty() ||
                                                 !NtupleNamesVarSubtractSample.empty() ||
                                                 NtupleFileSufVarSubtractSample!=""    ||
                                                 NtupleNameSufVarSubtractSample!="");


                    if (VarSubtract) {
                        TH1D* hSubtract = GetHistogram(region.get(), sample.get(), syst, VarIsUp, VarSubtract);
                        // Systematic = variation - subtracted + nominal (later replaced with Reference if available)
                        hVar->Add(hSubtract, -1);
                        hVar->Add(sh->fHist.get());
                    }

                    // Obtain relative variation with respect to a reference sample if available
                    if(syst->fReferenceSample!="" && region->GetSampleHist(syst->fReferenceSample)!=nullptr){
                        // EFT block
                        if(sh->fName.rfind("SM_", 0) == 0 && sh->fName.find("_bin") != std::string::npos && sample->fType == Sample::SampleType::EFT){
                            size_t found = sh->fName.find("_bin");
                            int BinNum = std::stoi(sh->fName.substr(found+4));

                            WriteDebugStatus("NtupleReader::ReadNtuples", "Sample being varied is an EFT sample at a specific bin");
                            WriteDebugStatus("NtupleReader::ReadNtuples", "Bin number:\t" + BinNum);
                            WriteDebugStatus("NtupleReader::ReadNtuples", variation + " Variation BEFORE reference sample:");
                            WriteDebugStatus("NtupleReader::ReadNtuples", Form("%f",hVar->GetBinContent(BinNum+1)));

                            const TH1* href = region->GetSampleHist(syst->fReferenceSample)->fHist.get();
                            const TH1* hnom = region->GetSampleHist(sample->fName )->fHist.get();

                            // get copies with no error on bins
                            auto hrefTmp = Common::GetHistCopyNoError(href);
                            auto hnomTmp = Common::GetHistCopyNoError(hnom);

                            double divider    = hrefTmp.get()->GetBinContent(BinNum+1);
                            double multiplier = hnomTmp.get()->GetBinContent(BinNum+1);


                            double newcontent = hVar->GetBinContent(BinNum+1)*multiplier/divider;
                            hVar->SetBinContent(BinNum+1, newcontent);
                            WriteDebugStatus("NtupleReader::ReadNtuples", variation + " Variation AFTER reference sample:");
                            WriteDebugStatus("NtupleReader::ReadNtuples", Form("%f",hVar->GetBinContent(BinNum+1)));
                        }
                        else{
                            TH1* href = region->GetSampleHist(syst->fReferenceSample)->fHist.get();
                            TH1* hnom = region->GetSampleHist(sample->fName )->fHist.get();
                            // Protection added: fix empty bins before starting to divide and multiply
                            for(int i_bin=0;i_bin<href->GetNbinsX()+2;i_bin++)  if(href->GetBinContent(i_bin)<=1e-6) href->SetBinContent(i_bin,1e-6);
                            for(int i_bin=0;i_bin<hVar->GetNbinsX()+2;i_bin++) if(hVar ->GetBinContent(i_bin)<=1e-6) hVar ->SetBinContent(i_bin,1e-6);
                            for(int i_bin=0;i_bin<href->GetNbinsX()+2;i_bin++)  if(href->GetBinContent(i_bin)<=1e-6) hVar ->SetBinContent(i_bin,1e-6); // avoid multiplying by 1e6
                            //
                            if (VarSubtract){
                                hVar->Add( hnom, -1 );
                                hVar->Add( href );
                            }
                            hVar->Divide(  href );
                            hVar->Multiply( hnom );
                        }
                    } // End reference sample block
                    //if (hVar==nullptr)  hVar   = static_cast<TH1D*>(region->GetSampleHist(sample->fName )->fHist.get());
                    VarHistos.push_back(hVar);

                } // end loop over up down

                hUp = static_cast<TH1D*>(VarHistos.at(0)->Clone(Form("h_%s_%s_%sUp",region->fName.c_str(),sample->fName.c_str(),syst->fStoredName.c_str())));
                hDown = static_cast<TH1D*>(VarHistos.at(1)->Clone(Form("h_%s_%s_%sDown",region->fName.c_str(),sample->fName.c_str(),syst->fStoredName.c_str())));

                /*
                    Add systematic (both variations) now to sample trex object
                */
                std::shared_ptr<SystematicHist> SystHisto = sh->AddHistoSyst(syst->fName,
                                                                             syst->fStoredName,
                                                                             hUp,
                                                                             hDown);
                SystHisto->fSystematic = syst_shared_ptr;

                SystHisto->fScaleUp = syst->fScaleUp;
                if(syst->fScaleUpRegions.size()!=0)
                    if(syst->fScaleUpRegions[region->fName]!=0)
                        SystHisto->fScaleUp *= syst->fScaleUpRegions[region->fName];

                SystHisto->fScaleDown = syst->fScaleDown;
                if(syst->fScaleDownRegions.size()!=0)
                    if(syst->fScaleDownRegions[region->fName]!=0)
                        SystHisto->fScaleDown *= syst->fScaleDownRegions[region->fName];
            } // end syst loop
        }// end sample loop
        ChannelIdx++;
    }   // end region loop
}

void NtupleReader::DefineVariable(int regIter){
    TH1::StatOverflows(true);  //////  What is the defaut in root for this ???
    WriteDebugStatus("NtupleReader::DefineVariable", "//////// --------");
    WriteDebugStatus("NtupleReader::DefineVariable", "// DEBUG CORR VAR");
    TH1* h1 = new TH1D("h1","h1",1,-2000.,1000.);
    TH1* h2 = new TH1D("h2","h2",1,-2000.,1000.);
    std::string fullSelection;
    std::string fullMCweight;
    std::vector<std::string> fullPaths;

    // copy of NtupleReading function.
    for(std::size_t i_smp = 0; i_smp < fFitter->fSamples.size(); ++i_smp) {
        WriteDebugStatus("NtupleReader::DefineVariable", "Processing sample : " + fFitter->fSamples[i_smp]->fName);
        if(fFitter->fSamples[i_smp]->fType==Sample::SampleType::DATA) continue;
        if(fFitter->fSamples[i_smp]->fType==Sample::SampleType::BOOTSTRAPDATA) continue;
        if(Common::FindInStringVector(fFitter->fSamples[i_smp]->fRegions,fFitter->fRegions[regIter]->fName)<0 ) continue;
        WriteDebugStatus("NtupleReader::DefineVariable", " -> is used in the considered region");
        //
        // set selection, weight and paths (no variables)
        fullSelection = fFitter->FullSelection(  fFitter->fRegions[regIter].get(),fFitter->fSamples[i_smp].get());
        fullMCweight  = fFitter->FullWeight(     fFitter->fRegions[regIter].get(),fFitter->fSamples[i_smp].get());
        fullPaths     = fFitter->FullNtuplePaths(fFitter->fRegions[regIter].get(),fFitter->fSamples[i_smp].get());
        //
        for(unsigned int i_path=0;i_path<fullPaths.size();i_path++){
            WriteDebugStatus("TRExFit::DefineVariable", " -> Retrieving : " + fFitter->fRegions[regIter]->fCorrVar1 +
                                                        " w/ weight " + fullMCweight + "*" + fullSelection  +
                                                        " from " +  fullPaths[i_path]);
            TH1* htmp1 = new TH1D("htmp1","htmp1",1,-2000.,1000.);
            TH1* htmp2 = new TH1D("htmp2","htmp2",1,-2000.,1000.);
            TChain *t = new TChain();
            t->Add(fullPaths[i_path].c_str());
            t->Draw(Form("%s>>htmp1",fFitter->fRegions[regIter]->fCorrVar1.c_str()), Form("(%s)*(%s)",fullMCweight.c_str(),fullSelection.c_str()), "goff");
            t->Draw( Form("%s>>htmp2",fFitter->fRegions[regIter]->fCorrVar2.c_str()), Form("(%s)*(%s)",fullMCweight.c_str(),fullSelection.c_str()), "goff");
            delete t;
            //
            if(fFitter->fSamples[i_smp]->fType!=Sample::SampleType::DATA && fFitter->fSamples[i_smp]->fType!=Sample::SampleType::BOOTSTRAPDATA && fFitter->fSamples[i_smp]->fNormalizedByTheory) htmp1 -> Scale(fFitter->fLumi);
            if(fFitter->fSamples[i_smp]->fLumiScales.size()>i_path)  htmp1 -> Scale(fFitter->fSamples[i_smp]->fLumiScales[i_path]);
            else if(fFitter->fSamples[i_smp]->fLumiScales.size()==1) htmp1 -> Scale(fFitter->fSamples[i_smp]->fLumiScales[0]);
            //
            if(fFitter->fSamples[i_smp]->fType!=Sample::SampleType::DATA && fFitter->fSamples[i_smp]->fType!=Sample::SampleType::BOOTSTRAPDATA && fFitter->fSamples[i_smp]->fNormalizedByTheory) htmp2 -> Scale(fFitter->fLumi);
            if(fFitter->fSamples[i_smp]->fLumiScales.size()>i_path)  htmp2 -> Scale(fFitter->fSamples[i_smp]->fLumiScales[i_path]);
            else if(fFitter->fSamples[i_smp]->fLumiScales.size()==1) htmp2 -> Scale(fFitter->fSamples[i_smp]->fLumiScales[0]);
            //
            h1->Add(htmp1);
            h2->Add(htmp2);
            delete htmp1;
            delete htmp2;
        }
    }
    double mean1 = h1->GetMean();
    double rms1 = h1->GetRMS();
    double mean2 = h2->GetMean();
    double rms2 = h2->GetRMS();
    WriteDebugStatus("NtupleReader::DefineVariable", "the new variable : ( ( (" + fFitter->fRegions[regIter]->fCorrVar1 + ") - " + std::to_string(mean1) + " )*( (" +fFitter->fRegions[regIter]->fCorrVar2 + ")-" + std::to_string(mean2) + " ) )/( " + std::to_string(rms1) + " * " + std::to_string(rms2) + ")");
    fFitter->fRegions[regIter]->fVariable = Form("( ( (%s)-%f )*( (%s)-%f ) )/( %f * %f )",fFitter->fRegions[regIter]->fCorrVar1.c_str(),mean1,fFitter->fRegions[regIter]->fCorrVar2.c_str(),mean2,rms1,rms2);
    TH1::StatOverflows(false);  //////  What is the defaut in root for this ???
    delete h1;
    delete h2;
}
