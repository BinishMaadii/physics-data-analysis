// Class include
#include "TRExFitter/NormFactor.h"

// Framework includes
#include "TRExFitter/StatusLogbook.h"

// -------------------------------------------------------------------------------------------------
// class NormFactor

//__________________________________________________________________________________
//
NormFactor::NormFactor() : 
    fName(""),
    fNuisanceParameter(""),
    fTitle(""),
    fCategory(""),
    fSubCategory(""),
    fConst(false),
    fTau(0),
    fCorrelateUnfolding(""),
    fNominal(0),
    fMin(0),
    fMax(0)
{
}

//__________________________________________________________________________________
//
NormFactor::NormFactor(const std::string& name, double nominal, double min, double max, bool isConst, const std::string& subCategory) : 
    fName(name),
    fNuisanceParameter(name),
    fTitle(name),
    fCategory(""),
    fSubCategory(subCategory),
    fConst(isConst),
    fTau(0),
    fCorrelateUnfolding(""),
    fNominal(nominal),
    fMin(min),
    fMax(max)
{
    if (nominal < min) {
        WriteErrorStatus("NormFactor::NormFactor", "NormFactor " + fName + " has Nominal value smaller than Min");
        exit(EXIT_FAILURE);
    }
    if (nominal > max) {
        WriteErrorStatus("NormFactor::NormFactor", "NormFactor " + fName + " has Nominal value larger than Max");
        exit(EXIT_FAILURE);
    }
}

//__________________________________________________________________________________
//
void NormFactor::Print() const{
    if (fConst) WriteInfoStatus("NormFactor::Print", fName + "\t" + std::to_string(fNominal) + ", " + std::to_string(fMin) + ", " + std::to_string(fMax) + "  (CONSTANT)");
    else WriteInfoStatus("NormFactor::Print", fName + "\t" + std::to_string(fNominal) + ", " + std::to_string(fMin) + ", " + std::to_string(fMax));
}

//__________________________________________________________________________________
//
void NormFactor::SetNominalMinMax(const double nominal, const double min, const double max) {
    if (nominal < min) {
        WriteErrorStatus("NormFactor::SetNominalMinMax", "NormFactor " + fName + " has Nominal value smaller than Min");
        exit(EXIT_FAILURE);
    }
    if (nominal > max) {
        WriteErrorStatus("NormFactor::SetNominalMinMax", "NormFactor " + fName + " has Nominal value larger than Max");
        exit(EXIT_FAILURE);
    }

    fNominal = nominal;
    fMin     = min;
    fMax     = max;
}