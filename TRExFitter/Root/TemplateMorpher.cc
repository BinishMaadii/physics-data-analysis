#include "TRExFitter/TemplateMorpher.h"
#include "TRExFitter/Common.h"
#include "TRExFitter/Morphing.h"
#include "TRExFitter/Region.h"
#include "TRExFitter/SampleHist.h"
#include "TRExFitter/StatusLogbook.h"

#include "TCanvas.h"
#include "TGraphErrors.h"
#include "TGraph2DErrors.h"
#include "TF1.h"
#include "TF2.h"
#include "TF12.h"
#include "TLatex.h"
#include "TLegend.h"
#include "TSystem.h"

TemplateMorpher::TemplateMorpher(const std::string& name,
                                 const std::string& suffix) :
    fName(name),
    fSuffix(suffix),
    fFitDimensionality(TemplateMorpher::FIT_DIMENSIONALITY::ONE_DIMENSION),
    fFitFunction(TemplateMorpher::FIT_FUNCTION::QUADRATIC),
    fMorphingSetting(nullptr)
{
    gSystem->mkdir((fName+"/Templates").c_str());
}

void TemplateMorpher::SetMorphingSetting(const Morphing* m) {
    fMorphingSetting = m;
    fFitFunction = m->GetMorphingFunction();
}

void TemplateMorpher::ProcessTemplatesAndPlot(const std::vector<std::unique_ptr<Region> >& regions) {
    WriteInfoStatus("TemplateMorpher::ProcessTemplatesAndPlot", "Preparing histograms and formulae for the template morphing");
    std::ofstream out;
    out.open(fName+"/Templates/Parametrization.txt",std::ios::out);
    if (!out.is_open() || !out.good()) {
        WriteErrorStatus("TemplateMorpher::ProcessTemplatesAndPlot", "Cannot open file for reparametrisation output");
        exit(EXIT_FAILURE);
    }

    auto GetParamNames = [](const std::vector<std::pair<std::string, double> >& in) {
        std::vector<std::string> result;
        for (const auto& i : in) {
            result.emplace_back(i.first);
        }

        return result;
    };

    for (const auto& ireg : regions) {
        if (ireg->fRegionType == Region::RegionType::VALIDATION) continue;
        // get the list of targets for morphing
        std::vector<std::string> targets;
        for (const auto& isample : ireg->fSampleHists) {
            const auto& tmp = isample->fSample->fTemplateMorphing;
            if (tmp.empty()) continue;
            const std::string target = isample->fSample->fTemplateTarget;
            auto itr = std::find(targets.begin(), targets.end(), target);
            if (itr == targets.end()) {
                targets.emplace_back(target);
            }
        }

        std::vector<std::vector<std::string> > templateTypes;
        for (const auto& isample : ireg->fSampleHists) {
            const auto& tmp = isample->fSample->fTemplateMorphing;
            if (tmp.empty()) continue;
            const auto params = GetParamNames(tmp);
            auto itr = std::find(templateTypes.begin(), templateTypes.end(), params);
            if (itr == templateTypes.end()) {
                templateTypes.emplace_back(params);
            }
        }
        gSystem->mkdir((fName + "/Templates/" + ireg->fName).c_str());

        for (const auto& itarget : targets) {

            for (const auto& itype : templateTypes) {
                std::vector<std::shared_ptr<SampleHist> > morphSamples;
                std::string sampleName("");
                for (const auto& isample : ireg->fSampleHists) {
                    const auto& tmp = isample->fSample->fTemplateMorphing;
                    if (tmp.empty()) continue;
                    const auto params = GetParamNames(tmp);
                    if (params != itype) continue;
                    if (isample->fSample->fTemplateTarget != itarget && isample->fSample->fName != itarget) continue;
                    if (isample->fSample->fType != Sample::SampleType::GHOST) sampleName = isample->fSample->fName;
                    morphSamples.emplace_back(isample);
                }

                const auto& params = this->ProcessAndPlotOneRegion(morphSamples, ireg->fName, sampleName);

                /// @brief sampleName | bin | parameters
                const auto sampleParams = std::make_pair(sampleName, params);
                this->ParamsToString(ireg, sampleParams, &out);
            }
        }
    }
    out.close();
}

std::vector<std::vector<double> > TemplateMorpher::ProcessAndPlotOneRegion(const std::vector<std::shared_ptr<SampleHist> >& samples,
                                                                           const std::string& regName,
                                                                           const std::string& targetName) {

    if (samples.empty()) {
        WriteErrorStatus("TemplateMorpher::ProcessAndPlotOneRegion", "Samples passed are empty");
        exit(EXIT_FAILURE);
    }

    int nBins(0);

    std::size_t position(0);
    std::size_t nominalPosition(0);
    std::string param1("");
    std::string param2("");
    std::vector<std::pair<const TH1*, std::vector<std::pair<std::string, double> > > > histos;
    for (const auto& isample : samples) {
        const auto* tmp = isample->fHist.get();
        if (!tmp) {
            WriteErrorStatus("TemplateMorpher::ProcessAndPlotOneRegion", "Null ptr passed for sample: " + isample->fName);
            exit(EXIT_FAILURE);
        }
        nBins = tmp->GetNbinsX();
        if (isample->fSample->fType != Sample::SampleType::GHOST) nominalPosition = position;
        param1 = isample->fSample->fTemplateMorphing.at(0).first;
        if (fFitDimensionality == TemplateMorpher::FIT_DIMENSIONALITY::TWO_DIMENSIONS) {
            param2 = isample->fSample->fTemplateMorphing.at(1).first;
        }

        std::vector<std::pair<std::string, double> > templates;
        for (const auto& i : isample->fSample->fTemplateMorphing) {
            templates.emplace_back(i);
        }

        histos.emplace_back(std::make_pair(tmp, templates));
        ++position;
    }
    std::vector<std::vector<double> > params;

    for (int ibin = 1; ibin <= nBins; ++ibin) {
        /// @brief template histogram | templates | name of the template | value | nominal yield | yield error
        std::vector<std::tuple<std::vector<std::pair<std::string, double> >, double, double> > tuple;
        for (const auto& ihist : histos) {
            const double value = ihist.first->GetBinContent(ibin);
            const double error = ihist.first->GetBinError(ibin);
            tuple.emplace_back(std::make_tuple(ihist.second, value, error));
        }
        const double nominal = histos.at(nominalPosition).first->GetBinContent(ibin);

        if (fFitDimensionality == TemplateMorpher::FIT_DIMENSIONALITY::ONE_DIMENSION) {
            params.emplace_back(this->ProcessAndPlotOneBin1D(tuple, nominal, regName, ibin, param1, targetName));
        } else {
            params.emplace_back(this->ProcessAndPlotOneBin2D(tuple, nominal, regName, ibin, param1, param2, targetName));
        }
    }

    return params;
}

std::vector<double> TemplateMorpher::ProcessAndPlotOneBin1D(const std::vector<std::tuple<std::vector<std::pair<std::string, double> >, double, double> >& tuple,
                                                            const double nominal,
                                                            const std::string& regName,
                                                            const int bin,
                                                            const std::string& param1,
                                                            const std::string& targetName) const {
    std::vector<double> x;
    std::vector<double> y;
    std::vector<double> ex;
    std::vector<double> ey;

    for (const auto& itemplate : tuple) {
        x.emplace_back(std::get<0>(itemplate).at(0).second);
        ex.emplace_back(0.);
        y.emplace_back(std::get<1>(itemplate)/nominal);
        ey.emplace_back(std::get<2>(itemplate)/nominal);
    }

    const double min = *std::min_element(y.begin(), y.end());
    const double max = *std::max_element(y.begin(), y.end());

    TCanvas canvas("","",800,600);
    TGraphErrors graph(x.size(), x.data(), y.data(), ex.data(), ey.data());
    graph.GetXaxis()->SetTitle(param1.c_str());
    graph.GetYaxis()->SetTitle("Yield/Nominal template");
    graph.GetYaxis()->SetTitleOffset(1.5*graph.GetYaxis()->GetTitleOffset());
    graph.GetYaxis()->SetRangeUser(0.98*min, 1.03*max);
    graph.Draw("AP");
    int nPars = 0;
    if (fFitFunction == TemplateMorpher::FIT_FUNCTION::LINEAR) {
        nPars = 2;
    } else if (fFitFunction == TemplateMorpher::FIT_FUNCTION::QUADRATIC) {
        nPars = 3;
    } else if (fFitFunction == TemplateMorpher::FIT_FUNCTION::CUBIC) {
        nPars = 4;
    } else if (fFitFunction == TemplateMorpher::FIT_FUNCTION::QUARTIC) {
        nPars = 5;
    }
    const double minX = *std::min_element(x.begin(), x.end());
    const double maxX = *std::max_element(x.begin(), x.end());
    TF1 func("func",this->FitFunc().c_str(), minX, maxX);
    for (int i = 0; i < nPars; ++i) {
        if (fMorphingSetting->HasStartValue(targetName, regName, bin-1, i)) {
            const double value = fMorphingSetting->ParamStartValue(targetName, regName, bin-1, i);
            WriteDebugStatus("TemplateMorpher::ProcessAndPlotOneBin1D", "Region: " + regName + ", target: " + targetName + " bin: " + std::to_string(bin-1) + " setting parameter: " + std::to_string(i) + " start value to " + std::to_string(value));
            func.SetParameter(i, value);
        }
        if (fMorphingSetting->HasParamLimits(targetName, regName, bin-1, i)) {
            const auto& tmp = fMorphingSetting->ParamLimits(targetName, regName, bin-1, i);
            WriteDebugStatus("TemplateMorpher::ProcessAndPlotOneBin1D", "Region: " + regName + ", target: " + targetName + " bin: " + std::to_string(bin-1) + " setting parameter: " + std::to_string(i) + " limits to " + std::to_string(tmp.first) + ", " + std::to_string(tmp.second));
            func.SetParLimits(i, tmp.first, tmp.second);
        }
    }
    func.SetLineColor(kRed);
    graph.Fit(&func, "RQ");

    const double chi2 = func.GetChisquare();
    const int ndof = func.GetNDF();

    if (ndof > 0 && (chi2/ndof > fMorphingSetting->GetChi2WarningLimit())) {
        WriteWarningStatus("TemplateMorpher::ProcessAndPlotOneBin1D", "Chi^2/NDF > 1.5 for region: " + regName + " in bin: " + std::to_string(bin));
    }

    TLegend leg(0.7,0.7,0.9,0.9);
    leg.AddEntry(&graph, "Template yields", "p");
    leg.AddEntry(&func, "Fit function", "l");
    leg.Draw("same");

    TLatex l;
    l.SetNDC();
    l.SetTextAlign(12);
    l.DrawLatex(0.3, 0.8,("Region: " + regName + ", bin: " + std::to_string(bin)).c_str());
    l.DrawLatex(0.3, 0.7,("Target: " + targetName).c_str());
    l.DrawLatex(0.3, 0.65,Form("#chi^{2}/NDF = %.2f/%i", chi2, ndof));

    const std::string printPath = fName + "/Templates/" + regName + "/" + targetName + "_Bin_" + std::to_string(bin);

    Common::SaveCanvasAs(canvas, printPath);

    std::vector<double> params(nPars);
    for (int i = 0; i < nPars; ++i) {
        params.at(i) = func.GetParameter(i);
    }

    return params;
}

std::vector<double> TemplateMorpher::ProcessAndPlotOneBin2D(const std::vector<std::tuple<std::vector<std::pair<std::string, double> >, double, double> >& tuple,
                                                            const double nominal,
                                                            const std::string& regName,
                                                            const int bin,
                                                            const std::string& param1,
                                                            const std::string& param2,
                                                            const std::string& targetName) const {

    std::vector<double> x;
    std::vector<double> y;
    std::vector<double> z;
    std::vector<double> ex;
    std::vector<double> ey;
    std::vector<double> ez;

    for (const auto& itemplate : tuple) {
        x.emplace_back(std::get<0>(itemplate).at(0).second);
        ex.emplace_back(0.);
        y.emplace_back(std::get<0>(itemplate).at(1).second);
        ey.emplace_back(0.);
        z.emplace_back(std::get<1>(itemplate)/nominal);
        ez.emplace_back(std::get<2>(itemplate)/nominal);
    }

    const double min = *std::min_element(z.begin(), z.end());
    const double max = *std::max_element(z.begin(), z.end());
    TCanvas canvas("","",800,600);
    canvas.SetTopMargin(0.08);
    TGraph2DErrors graph(x.size(), x.data(), y.data(), z.data(), ex.data(), ey.data(), ez.data());
    graph.GetXaxis()->SetTitle(param1.c_str());
    graph.GetYaxis()->SetTitle(param2.c_str());
    graph.GetZaxis()->SetTitle("Yield/Nominal template");
    graph.GetZaxis()->SetRangeUser(0.98*min, 1.03*max);

    int nPars = 0;
    if (fFitFunction == TemplateMorpher::FIT_FUNCTION::LINEAR) {
        nPars = 3;
    } else if (fFitFunction == TemplateMorpher::FIT_FUNCTION::QUADRATIC) {
        nPars = 6;
    } else if (fFitFunction == TemplateMorpher::FIT_FUNCTION::CUBIC) {
        nPars = 10;
    } else if (fFitFunction == TemplateMorpher::FIT_FUNCTION::QUARTIC) {
        nPars = 15;
    }
    const double minX = *std::min_element(x.begin(), x.end());
    const double maxX = *std::max_element(x.begin(), x.end());
    const double minY = *std::min_element(y.begin(), y.end());
    const double maxY = *std::max_element(y.begin(), y.end());

    TF2 func("func",this->FitFunc().c_str(), minX, maxX, minY, maxY);
    for (int i = 0; i < nPars; ++i) {
        if (fMorphingSetting->HasStartValue(targetName, regName, bin-1, i)) {
            const double value = fMorphingSetting->ParamStartValue(targetName, regName, bin-1, i);
            WriteDebugStatus("TemplateMorpher::ProcessAndPlotOneBin2D", "Region: " + regName + ", target: " + targetName + " bin: " + std::to_string(bin-1) + " setting parameter: " + std::to_string(i) + " start value to " + std::to_string(value));
            func.SetParameter(i, value);
        }
        if (fMorphingSetting->HasParamLimits(targetName, regName, bin-1, i)) {
            const auto& tmp = fMorphingSetting->ParamLimits(targetName, regName, bin-1, i);
            WriteDebugStatus("TemplateMorpher::ProcessAndPlotOneBin2D", "Region: " + regName + ", target: " + targetName + " bin: " + std::to_string(bin-1) + " setting parameter: " + std::to_string(i) + " limits to " + std::to_string(tmp.first) + ", " + std::to_string(tmp.second));
            func.SetParLimits(i, tmp.first, tmp.second);
        }
    }
    func.SetLineColor(kRed);
    graph.Fit(&func, "RQ");
    func.Draw("surf1");
    graph.Draw("ap same");

    const double chi2 = func.GetChisquare();
    const int ndof = func.GetNDF();

    if (ndof > 0 && (chi2/ndof > fMorphingSetting->GetChi2WarningLimit())) {
        WriteWarningStatus("TemplateMorpher::ProcessAndPlotOneBin2D", "Chi^2/NDF > " + std::to_string(fMorphingSetting->GetChi2WarningLimit()) + " for region: " + regName + " in bin: " + std::to_string(bin));
    }

    TLegend leg(0.85,0.85,0.99,0.99);
    leg.AddEntry(&graph, "Template yields", "p");
    leg.AddEntry(&func, "Fit function", "l");
    leg.Draw("same");

    TLatex l;
    l.SetNDC();
    l.SetTextAlign(12);
    l.DrawLatex(0.1, 0.95,("Region: " + regName + ", bin: " + std::to_string(bin)).c_str());
    l.DrawLatex(0.1, 0.90,("Target: " + targetName).c_str());
    l.DrawLatex(0.1, 0.85,Form("#chi^{2}/NDF = %.2f/%i", chi2, ndof));

    const std::string printPath = fName + "/Templates/" + regName + "/" + targetName + "_Bin_" + std::to_string(bin);

    Common::SaveCanvasAs(canvas, printPath);

    if(fMorphingSetting->GetMake1DProjections()){
        //create and print 1D projections of 2D parametrisation
        for(int iparam=0; iparam < 2; iparam++){
            //only do it once per x-value!
            std::vector<double> processed_params;
            std::vector<double> curr_params;
            if(iparam == 0) {curr_params = x;}
            else {curr_params = y;}

            for(const auto & curr : curr_params){
                bool already_processed = false;
                for(const auto & old_x : processed_params){
                    if( std::abs(old_x - curr) < 1.e-4 ){
                        already_processed = true;
                    }
                }
                if(already_processed) continue;
                else {processed_params.push_back(curr); }
                std::unique_ptr<TF12> f12;
                if(iparam == 0) f12 = std::make_unique<TF12>("f12",&func,curr,"y");
                else f12 = std::make_unique<TF12>("f12",&func,curr,"x");
                //create a TGraphErrors object for the points with x = curr
                std::vector<double> proj_x, proj_y, proj_ex, proj_ey;
                for(int ip=0; ip < graph.GetN(); ip++){
                    double ipx,ipy,ipz;
                    if(iparam == 0) { graph.GetPoint(ip,ipx,ipy,ipz); }
                    else { graph.GetPoint(ip,ipy,ipx,ipz); }

                    if( std::abs(ipx - curr) < 1.e-4){
                        proj_x.push_back(ipy);
                        proj_y.push_back(ipz);
                        proj_ex.push_back(0.);
                        proj_ey.push_back(graph.GetErrorZ(ip));
                    }
                }

                double projx_min = *std::min_element(proj_x.begin(), proj_x.end());
                double projx_max = *std::max_element(proj_x.begin(), proj_x.end());
                double min1d = *std::min_element(proj_y.begin(), proj_y.end());
                double max1d = *std::max_element(proj_y.begin(), proj_y.end());
                if( f12->GetMinimum(projx_min,projx_max) < min1d) {min1d = f12->GetMinimum(projx_min,projx_max); }
                if( f12->GetMaximum(projx_min,projx_max) > max1d) {max1d = f12->GetMaximum(projx_min,projx_max); }
                TGraphErrors graph1d (proj_x.size(),proj_x.data(),proj_y.data(),proj_ex.data(),proj_ey.data());
                graph1d.GetYaxis()->SetRangeUser(0.98*min1d,1.03*max1d);
                graph1d.GetXaxis()->SetRangeUser(0.98*projx_min,1.03*projx_max);
                f12->GetYaxis()->SetRangeUser(0.98*min1d,1.03*max1d);
                f12->GetXaxis()->SetRangeUser(0.98*projx_min,1.03*projx_max);
                f12->SetLineColor(kRed);
                if(iparam == 0){f12->GetXaxis()->SetTitle(param2.c_str());}
                else {f12->GetXaxis()->SetTitle(param1.c_str());}
                f12->GetYaxis()->SetTitle("Template yields");
                f12->Draw();
                graph1d.Draw("P SAME");

                TLegend leg1d(0.7,0.7,0.9,0.9);
                leg1d.AddEntry(&graph1d, "Template yields", "p");
                leg1d.AddEntry(f12.get(), ("1D projection ("+param1+"="+std::to_string(curr)+")").c_str(), "l");
                leg1d.Draw("same");

                TLatex l1d;
                l1d.SetNDC();
                l1d.SetTextAlign(12);
                l1d.DrawLatex(0.3, 0.8,("Region: " + regName + ", bin: " + std::to_string(bin)).c_str());
                std::string strCurr = std::to_string(curr);
                std::replace(strCurr.begin(),strCurr.end(),'.','p');

                if(bin == 1) {
                    if(iparam == 0) gSystem->mkdir(( fName + "/Templates/" + regName + "/" + targetName + "_Proj1D_"+ param1  + strCurr ).c_str());
                    else gSystem->mkdir(( fName + "/Templates/" + regName + "/" + targetName + "_Proj1D_"+ param2  + strCurr ).c_str());
                }

                std::string printPath1d;
                if(iparam == 0) printPath1d = fName + "/Templates/" + regName + "/" + targetName + "_Proj1D_"+ param1  + strCurr + "/Bin_" + std::to_string(bin)+".";
                else printPath1d = fName + "/Templates/" + regName + "/" + targetName + "_Proj1D_"+ param2  + strCurr + "/Bin_" + std::to_string(bin);

                Common::SaveCanvasAs(canvas, printPath1d);
            }
        }
    }

    std::vector<double> params(nPars);
    for (int i = 0; i < nPars; ++i) {
        params.at(i) = func.GetParameter(i);
    }

    return params;
}

std::string TemplateMorpher::FitFunc() const {
    if (fFitDimensionality == TemplateMorpher::FIT_DIMENSIONALITY::ONE_DIMENSION) {
        if (fFitFunction == TemplateMorpher::FIT_FUNCTION::LINEAR) {
            return "[0]*x + [1]";
        } else if (fFitFunction == TemplateMorpher::FIT_FUNCTION::QUADRATIC) {
            return "[0]*x*x + [1]*x + [2]";
        } else if (fFitFunction == TemplateMorpher::FIT_FUNCTION::CUBIC) {
            return "[0]*x*x* + [1]*x*x + [2]*x + [3]";
        } else if (fFitFunction == TemplateMorpher::FIT_FUNCTION::QUARTIC) {
            return "[0]*x*x*x*x + [1]*x*x*x + [2]*x*x + [3]*x + [4]";
        }
    } else {
        if (fFitFunction == TemplateMorpher::FIT_FUNCTION::LINEAR) {
            return "[0] * x + [1] * y + [2]";
        } else if (fFitFunction == TemplateMorpher::FIT_FUNCTION::QUADRATIC) {
            return "[0]*x*x + [1]*y*y + [2]*x*y + [3]*x + [4]*y + [5]";
        } else if (fFitFunction == TemplateMorpher::FIT_FUNCTION::CUBIC) {
            return "[0]*x*x*x + [1]*x*x*y + [2]*x*y*y + [3]*y*y*y"
                   "+ [4]*x*x + [5]*x*y + [6]*y*y"
                   "+ [7]*x + [8]*y "
                   "+ [9]";
        } else if (fFitFunction == TemplateMorpher::FIT_FUNCTION::QUARTIC) {
            return "[0]*x*x*x*x + [1]*x*x*x*y + [2]*x*x*y*y + [3]*x*y*y*y + [4]*y*y*y*y"
                   "+ [5]*x*x*x + [6]*x*x*y + [7]*x*y*y + [8]*y*y*y + [9]*x*x + [10]*x*y"
                   "+ [11]*y*y + [12]*x + [13]*y + [14]";
        }
    }

    return "";
}

void TemplateMorpher::ParamsToString(const std::unique_ptr<Region>& region,
                                     const std::pair<std::string, std::vector<std::vector<double> > >& params,
                                     std::ofstream* out) const {

    std::string param1("");
    std::string param2("");
    std::vector<double> values1;
    std::vector<double> values2;
    double nominal1(0.);
    double nominal2(0.);
    for (const auto& isample : region->fSampleHists) {
        if (isample->fSample->fTemplateMorphing.empty()) continue;
        param1 = isample->fSample->fTemplateMorphing.at(0).first;
        values1.emplace_back(isample->fSample->fTemplateMorphing.at(0).second);
        if (isample->fSample->fType != Sample::SampleType::GHOST) nominal1 = isample->fSample->fTemplateMorphing.at(0).second;
        if (fFitDimensionality == TemplateMorpher::FIT_DIMENSIONALITY::TWO_DIMENSIONS) {
            param2 = isample->fSample->fTemplateMorphing.at(1).first;
            values2.emplace_back(isample->fSample->fTemplateMorphing.at(1).second);
            if (isample->fSample->fType != Sample::SampleType::GHOST) nominal2 = isample->fSample->fTemplateMorphing.at(1).second;
        }
    }

    const double min1 = *std::min_element(values1.begin(), values1.end());
    const double max1 = *std::max_element(values1.begin(), values1.end());
    const double extra1 = fMorphingSetting->GetRangeScale()*std::abs(max1 - min1);

    double min2(0);
    double max2(0);
    double extra2(0);
    if (fFitDimensionality == TemplateMorpher::FIT_DIMENSIONALITY::TWO_DIMENSIONS) {
        min2   = *std::min_element(values2.begin(), values2.end());
        max2   = *std::max_element(values2.begin(), values2.end());
        extra2 = fMorphingSetting->GetRangeScale()*std::abs(max2 - min2);
    }

    const std::string& regName = region->fName;
    std::size_t bin(0);
    for (const auto& ibin : params.second) {
        std::stringstream ss;
        ss << std::scientific;

        if (fFitDimensionality == TemplateMorpher::FIT_DIMENSIONALITY::ONE_DIMENSION) {
            if (fFitFunction == TemplateMorpher::FIT_FUNCTION::LINEAR) {
                ss << ibin.at(0) << "*" << param1 << "+" << ibin.at(1);
            } else if (fFitFunction == TemplateMorpher::FIT_FUNCTION::QUADRATIC){
                ss << ibin.at(0) << "*" << param1 << "*" << param1 << "+" << ibin.at(1) << "*" << param1 << "+" << ibin.at(2);
            } else if (fFitFunction == TemplateMorpher::FIT_FUNCTION::CUBIC){
                ss <<  ibin.at(0) << "*" << param1 << "*" << param1 << "*" << param1
                   << "+" << ibin.at(1) << "*" << param1 << "*" << param1
                   << "+" << ibin.at(2) << "*" << param1
                   << "+" << ibin.at(3);
            } else if (fFitFunction == TemplateMorpher::FIT_FUNCTION::QUARTIC){
                ss << ibin.at(0) << "*" << param1 << "*" << param1 << "*" << param1 << "*" << param1
                   << "+" << ibin.at(1) << "*" << param1 << "*" << param1 << "*" << param1
                   << "+" << ibin.at(2) << "*" << param1 << "*" << param1
                   << "+" << ibin.at(3) << "*" << param1
                   << "+" << ibin.at(4);
            }
        } else {
            if (fFitFunction == TemplateMorpher::FIT_FUNCTION::LINEAR) {
                ss << ibin.at(0) << "*" << param1 << "+" << ibin.at(1) << "*" << param2 << "+" << ibin.at(2);
            } else if (fFitFunction == TemplateMorpher::FIT_FUNCTION::QUADRATIC) {
                ss << ibin.at(0) << "*" << param1 << "*" << param1
                   << "+" << ibin.at(1) << "*" << param2 << "*" << param2
                   << "+" << ibin.at(2) << "*" << param1 << "*" << param2
                   << "+" << ibin.at(3) << "*" << param1
                   << "+" << ibin.at(4) << "*" << param2
                   << "+" << ibin.at(5);
            } else if (fFitFunction == TemplateMorpher::FIT_FUNCTION::CUBIC) {
                ss << ibin.at(0) << "*" << param1 << "*" << param1 << "*" << param1
                   << "+" << ibin.at(1) << "*" << param1 << "*" << param1 << "*" << param2
                   << "+" << ibin.at(2) << "*" << param1 << "*" << param2 << "*" << param2
                   << "+" << ibin.at(3) << "*" << param2 << "*" << param2 << "*" << param2
                   << "+" << ibin.at(4) << "*" << param1 << "*" << param1
                   << "+" << ibin.at(5) << "*" << param1 << "*" << param2
                   << "+" << ibin.at(6) << "*" << param2 << "*" << param2
                   << "+" << ibin.at(7) << "*" << param1
                   << "+" << ibin.at(8) << "*" << param2
                   << "+" << ibin.at(9);
            } else if (fFitFunction == TemplateMorpher::FIT_FUNCTION::QUARTIC) {
                ss << ibin.at(0) << "*" << param1 << "*" << param1 << "*" << param1 << "*" << param1
                   << "+" << ibin.at(1) << "*" << param1 << "*" << param1 << "*" << param1 << "*" << param2
                   << "+" << ibin.at(2) << "*" << param1 << "*" << param1 << "*" << param2 << "*" << param2
                   << "+" << ibin.at(3) << "*" << param1 << "*" << param2 << "*" << param2 << "*" << param2
                   << "+" << ibin.at(4) << "*" << param2 << "*" << param2 << "*" << param2 << "*" << param2
                   << "+" << ibin.at(5) << "*" << param1 << "*" << param1 << "*" << param1
                   << "+" << ibin.at(6) << "*" << param1 << "*" << param1 << "*" << param2
                   << "+" << ibin.at(7) << "*" << param1 << "*" << param2 << "*" << param2
                   << "+" << ibin.at(8) << "*" << param2 << "*" << param2 << "*" << param2
                   << "+" << ibin.at(9) << "*" << param1 << "*" << param1
                   << "+" << ibin.at(10) << "*" << param1 << "*" << param2
                   << "+" << ibin.at(11) << "*" << param2 << "*" << param2
                   << "+" << ibin.at(12) << "*" << param1
                   << "+" << ibin.at(13) << "*" << param2
                   << "+" << ibin.at(14);
            }
        }

        if (fFitDimensionality == TemplateMorpher::FIT_DIMENSIONALITY::ONE_DIMENSION) {
           *out << regName << " " << params.first << " " << bin << " " << ss.str() << " " << param1 << "[" << nominal1 <<"," << (min1-extra1) << "," << (max1+extra1) << "]\n";
        } else {
           *out << regName << " " << params.first << " " << bin << " " << ss.str() << " " << param1 << "[" << nominal1 <<"," << (min1-extra1) << "," << (max1+extra1) << "],"
            << param2 << "[" << nominal2 << "," << min2-extra2 << "," << max2+extra2 << "]" <<"\n";
        }
        WriteDebugStatus("TemplateMorpher::ParamsToString", "Region " + regName + " " + "sample: " + params.first + " bin: " + std::to_string(bin) + ", formula: " + ss.str());
        ++bin;
    }
}

std::vector<std::pair<std::string, std::string> > TemplateMorpher::ReadParametrizationFile(const std::string& path, const std::string& region, const std::string& sample) {
    WriteInfoStatus("TemplateMorpher::ReadParametrizationFile", "Reading file: " + path + " for region: " + region);
    std::ifstream in;
    in.open(path.c_str(), std::ios::in);
    if (!in.is_open() || !in.good()) {
        WriteErrorStatus("TemplateMorpher::ReadParametrizationFile", "Cannot read txt file at " + path);
        exit(EXIT_FAILURE);
    }

    std::vector<std::pair<std::string, std::string> > result;

    std::string reg;
    std::string smp;
    int bin;
    std::string formula;
    std::string dependency;

    while(in >> reg >> smp >> bin >> formula >> dependency) {
        if (reg != region) continue;
        if (smp != sample) continue;
        result.emplace_back(std::make_pair(formula, dependency));
    }

    in.close();

    return result;
}
