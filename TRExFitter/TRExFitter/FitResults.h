#ifndef FITRESULTS_H
#define FITRESULTS_H

/// c++ includes
#include <algorithm> // std::max_element
#include <cmath>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

/// Forward class declaration
class CorrelationMatrix;
class NormFactor;
class NuisParameter;

class FitResults {
public:
    explicit FitResults();

    ~FitResults();

    FitResults(const FitResults& f) = delete;
    FitResults(FitResults&& f) = delete;
    FitResults& operator=(const FitResults& f) = delete;
    FitResults& operator=(FitResults&& f) = delete;

    //
    // Functions
    //
    void AddNuisPar(NuisParameter *par);

    /**
     * @brief Get the NP value
     *
     * @param p name of the NP
     * @return double
     */
    double GetNuisParValue(const std::string& p) const;

    /**
     * @brief Get the NP uncertainty up
     *
     * @param p name of the NP
     * @return double
     */
    double GetNuisParErrUp(const std::string& p) const;

    /**
     * @brief Get the NP uncertainty down
     *
     * @param p name of the NP
     * @return double
     */
    double GetNuisParErrDown(const std::string& p) const;

    /**
     * @brief Read the fit results file and and set the values
     * 
     * @param fileName path to the file 
     * @param blinded which parameters are blinded?
     * @return true if the file exists
     * @return false if the file does not exist
     */
    bool ReadFromTXT(const std::string& fileName, const std::vector<std::string>& blinded);
    // Enum to hold the pull significance combos
    enum class PullSigType {Regular, Rank, NoPullSig};
    void DrawNPPulls( const std::string &path, const std::string &category, const std::vector < std::shared_ptr<NormFactor> > &normFactors, const std::vector<std::string>& blinded, const PullSigType& pullSigType ) const;

    void DrawNormFactors(const std::string &path, const std::vector < std::shared_ptr<NormFactor> > &normFactor, const std::vector<std::string>& blinded ) const;
    void DrawGammaPulls(const std::string &path, const std::vector<std::string>& blinded ) const;

    /**
      * Function to draw correlation matrix
      * @param Path to the output file
      * @param Flag to include gammas on the matrix
      * @param Flag to set to use HEPData output format
      * @param Minimum correlation considered for plotting
      */
    void DrawCorrelationMatrix(const std::string& path, const bool& useGammas, const bool useHEPDataFormat, const double corrMin = -1., bool EFTonly=false, const std::vector<std::string>& POIs={} );
    void SetPOIPrecision(const int& precision){fPOIPrecision = precision;}
    void SetPlotLabel(const std::string& l){fPlotLabel = l;}
    std::size_t GetNPIndex(const std::string& p);

    //
    // Data members
    //
    std::vector<std::string> fNuisParToHide; // NPs to hide
    std::vector<std::string> fNuisParList; // NPs to show, ordered
    std::vector<std::string> fEFTNFs; // Only EFT NFs

    std::vector < std::shared_ptr<NuisParameter> > fNuisPar;
    std::unique_ptr<CorrelationMatrix> fCorrMatrix;
    std::string fOutFolder;

    int fPOIPrecision;
    std::string fPlotLabel;

    double fNLL;

    std::vector<std::string> fNuisParNames;

};

#endif
