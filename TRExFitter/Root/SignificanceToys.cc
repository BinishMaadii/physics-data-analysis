#include "TRExFitter/SignificanceToys.h"
#include "TRExFitter/Common.h"
#include "TRExFitter/StatusLogbook.h"

#include "RooRandom.h"
#include "RooAbsData.h"
#include "RooRealVar.h"
#include "RooStats/FrequentistCalculator.h"
#include "RooStats/HypoTestPlot.h"
#include "RooStats/HypoTestResult.h"
#include "RooStats/ModelConfig.h"
#include "RooStats/ProfileLikelihoodTestStat.h"
#include "RooStats/ToyMCSampler.h"

#include "TCanvas.h"
#include "TFile.h"

SignificanceToys::SignificanceToys() :
    fNtoysSplusB(0),
    fNtoysB(1000),
    fToysSeed(1234),
    fPlot(true),
    fOutputPath(""),
    fSignificanceSuffix("")
{
}

void SignificanceToys::RunToys(RooAbsData* data,
                               RooStats::ModelConfig* mcSplusb,
                               RooStats::ModelConfig* mcB) const {

    if (!data || !mcSplusb || !mcB) {
        WriteErrorStatus("SignificanceToys::RunToys", "Data or one of the ModelConfigs is nullptr!");
        return;
    }

    WriteInfoStatus("SignificanceToys::RunToys", "Running toys for significance (B-only toys: " + std::to_string(fNtoysB) + ", S+B toys" + std::to_string(fNtoysSplusB) + ")");

    mcSplusb->SetName("SplusBModel");

    RooRandom::randomGenerator()->SetSeed(fToysSeed);

    RooRealVar* poi = static_cast<RooRealVar*>(mcB->GetParametersOfInterest()->first());
    mcB->SetSnapshot(*poi);
    RooRealVar* poisb = static_cast<RooRealVar*>(mcSplusb->GetParametersOfInterest()->first());
    mcSplusb->SetSnapshot(*poisb);

    RooStats::FrequentistCalculator freqCalc(*data, *mcSplusb, *mcB);

    auto plr = std::make_unique<RooStats::ProfileLikelihoodTestStat>(*mcB->GetPdf());
    plr->SetOneSidedDiscovery(true);

    const RooArgSet* glbObs = mcSplusb->GetGlobalObservables();
    RooStats::ToyMCSampler *toymcs = static_cast<RooStats::ToyMCSampler*>(freqCalc.GetTestStatSampler());
    if (glbObs) {
        toymcs->SetGlobalObservables(*glbObs);
    }
    toymcs->SetTestStatistic(plr.get());

    if (!mcSplusb->GetPdf()->canBeExtended()) {
        toymcs->SetNEventsPerToy(1);
    }

    freqCalc.SetToys(fNtoysB, fNtoysSplusB);

    RooStats::HypoTestResult* r = freqCalc.GetHypoTest();
    r->SetPValueIsRightTail(true);
    r->SetBackgroundAsAlt(false);

    WriteInfoStatus("SignificanceToys::RunToys", "----------------------------------------------------");
    WriteInfoStatus("SignificanceToys::RunToys", "Results of the toys for significance");
    WriteInfoStatus("SignificanceToys::RunToys", "----------------------------------------------------");
    WriteInfoStatus("SignificanceToys::RunToys"," Significance " + std::to_string(r->Significance()) + " +- " + std::to_string(r->SignificanceError()));
    WriteInfoStatus("SignificanceToys::RunToys", "----------------------------------------------------");

    if (fPlot) {
        WriteInfoStatus("SignificanceToys::RunToys", "Printing output plot to " + fOutputPath);
        TCanvas c{};
        auto plot = std::make_unique<RooStats::HypoTestPlot>(*r);
        plot->SetLogYaxis(true);
        plot->Draw();
        c.Draw();
        Common::SaveCanvasAs(c, fOutputPath+"/SignificanceToysResult");
    }

    this->RootOutput(r);
}

void SignificanceToys::RootOutput(RooStats::HypoTestResult* result) const {
    WriteInfoStatus("SignificanceToys::RootOutput", "Storing the toys results in: " + fOutputPath+"/Toys"+fSignificanceSuffix+".root");
    std::unique_ptr<TFile> file(TFile::Open((fOutputPath+"/Toys"+fSignificanceSuffix+".root").c_str(), "RECREATE"));
    if (!file) {
        WriteErrorStatus("SignificanceToys::RootOutput", "Cannot open file at: " + fOutputPath+"/Toys"+fSignificanceSuffix+".root");
        return;
    }
    result->Write();

    file->Write();
    file->Close();
}
