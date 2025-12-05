# Settings for TRExFitter blocks

## Standard fit
The following settings are for normal fits, performed without the action `m`.
The `Job` block subcategories are provided only to make the reading of the settings easier and *should not* be used in the config file.

### `Job` block settings
| **Option** | **Function** |
| ---------- | ------------ |
| **General**                  | |
| ExperimentLabel              | the name of the experiment (e.g. "ATLAS"). The default is `ATLAS` |
| Label                        | the label which will be shown on plots, if 'NONE' is set, no label will be shown |
| POI                          | the name of the parameter of interest; this should correspond to a NormFactor defined below. It is possible to define more than one POI, as a comma-separated list |
| ReadFrom                     | can be HIST or NTUP; default is HIST |
| Lumi                         | value to scale all the "NormalizedByTheory" samples |
| LumiScale                    | additional value to scale 'after' histogram creation (for fast scaling) IMPORTANT: use it only if you know what you are doing!! |
| DebugLevel                   | 0 = prints only Warning and Errors, 1 = additionally prints Info messages, 2 = additionally prints Debug messages, >2 additionally prints Verbose messages. For option <2 RooFit/Roostats messages will be heavily suppressed |
| Logo                         | is set to TRUE will print the `TRExFitter` logo |
| HistoChecks                  | NOCRASH: means that if an error is found in the input histograms, the code continues (with only warnings) -- default leads to a crash in case of problem, if set to NOCRASH, also prints warning instead of error (and crash) when input files are not found for the histogram building step |
| SplitHistoFiles              | set this to TRUE to have histogram files split by region (useful with many regions and/or run in parallel) |
| ImageFormat                  | png, pdf or eps |
| SmoothingOption              | Choose which smoothing option to use, allowed parameters are: MAXVARIATION (default), TTBARRESONANCE (see also [FAQ section](faq.md)), COMMONTOOLSMOOTHMONOTONIC, COMMONTOOLSMOOTHPARABOLIC, TCHANNEL, KERNELRATIOUNIFORM, KERNELDELTAGAUSS or KERNELRATIOGAUSS. |
| CorrectNormForNegativeIntegral | By default, if there are samples with negative yields in some bins, the total integral over that sample will be re-scaled after the yield in the negative bins was corrected to 1e-6, such that the total yield across the sample in this region is consistent with the yield before fixing the negative bins. If this option is set to TRUE (by default, it is FALSE), then this re-scaling will also happen if the total yield initially was negative. This can lead to unexpected behavior (expert option, proceed with caution). |
| MergeUnderOverFlow           | if set to TRUE, the underflow content of each histogram is added to the first bin and the overflow to the last one (default is FALSE for HIST inputs and TRUE for NTUP inputs) |
| SuppressNegativeBinWarnings  | If set to TRUE, will suppress warning messages about negative or 0 content in bins |
| Bootstrap                    | (only works with NTUP inputs) if set, the bootstrap method wil be used; the argument should be a string like `bsWeight(BootstrapIdx,eventNumber,mcChannelNumber)`, where `bsWeight` should be loaded with `CustomFunctions: "bsWeight.C"` and eventNumber and mcChannelNumber should be existing branches for all the MC ntuples; then, to produce the i-th bootstrap pseudo-experiment, or to run on it (e.g. to perform a fit) the command-line option `BootstrapIdx=<i>` should be given, with `<i>=0,1,2,3...`. Alternatively there is default function `util/BootstrapDefault.C` which would be called as `BootstrapDefault(eventNumber+mcChannelNumber+BootstrapIdx)`. |
| BootstrapSyst                | Specifies the systematics for which should be the bootstrap done. |
| BootstrapSample              | Specifies the sample for which should be the bootstrap done. Nominal and all correlated systematics are smeared, correlated systematics are specificied using IsCorrelated option. |
| BootstrapNomHistos              | Specifies a directory in which histograms of systematics/samples that aren't bootstrapped live. The code will look for non bootstrapped histograms in this directory if provided, otherwise it will look for them in the same directory as the config's histograms. This is useful to run the `n` step only for the bootstrapped systematic/sample.|
| ReplacementFile              | allows usage of placeholders in the config, which will be overwritten by values provided in an external file; see Replacement file section in the README |
| CustomIncludePaths           | can be used in case the user wants to add include path(s) needed when reading custom-functions (same as typing `.include /path/to/include` before calling `.L myMacro.C`) |
| AllowWrongRegionSample       | Can be TRUE or FALSE (default). When set to TRUE code will print only warnings when chosen samples or regions for various options are not defined. When set to FALSE the code will print errors and stop when the samples/regions are not defined. |
| MaxNtupleEvents              | valid only for option NTUP; if set to N, only first N entries per ntuple read (useful for debugging) |
| CustomFunctions              | list of .C files with definition and implementation of functions to be used in strings defining selections or weights (see this link: https://wiki.physik.uzh.ch/lhcb/root:ttreedraw, notice that the file and function names should match and that all the arguments of the function should have default values) |
| CustomFunctionsExecutes      | semicolon seperated list of functions to be executed right after the loading .C files, in case of any initialization step required before filling ntuples (can be set via a command line option 'CustomFunctionsExecutes') |
| MCweight                     | only for option NTUP; string defining the weight (for MC samples only) |
| Selection                    | only for option NTUP; string defining the selection |
| DoExtendedCovariances        | If set to `TRUE` (default is `FALSE`) will produce covaraince matrices for each systematic and the stat only part as well as the linear sum of these matrices. To be able to do this, you need to run the usual fit, then run with `StatOnlyFit=TRUE` in the command line and rerun the `f` step (this is needed for the stat only covariance matrix) and then you need to run the usual ranking (this is needed for the systematic covariance matrices). The matrices are created during the plotting part of the ranking and are stored in `Covariances/` folder. When using the `HEPDataFormat: TRUE` setting, will also produce the HEPData format for these matrices. |
| **Paths**                    | |
| HistoPath(s)                 | valid only for option HIST above is selected; it's the path(s) where the input root files containing the histograms are stored |
| HistoFile(s)                 | valid only for option HIST; it's the file name(s) where the input root files containing the histograms are stored |
| HistoName(s)                 | valid only for option HIST; it's the histogram name(s) to read from the file(s) |
| HistoNameNominal             | valid only for option HIST; name of the nominal histogram, in case the systematic histogram names cannot be build by suffixing but instead replace the nominal name. Behaves like HistoNameSuff for Systematics if Nominal was a Systematic |
| NtuplePath(s)                | valid only for option NTUP; it's the path(s) where the input root files containing the ntuples are stored |
| NtupleFile(s)                | valid only for option NTUP; it's the file names(s) where the input root files containing the ntuples are stored |
| NtupleName(s)                | valid only for option HIST; it's the tree name(s) to read from the file(s) |
| UseFriend                    | If set to `TRUE` (`FALSE` as default), will load another set of ntuples along with the NtuplePath(s) using root friend tree feature|
| FriendPath(s)                | valid only for option UseFriend is true; it's the path(s) where the input root files containing the ntuples to be added as friend to NtuplePaths|
| InputFolder                  | specify it to read fit input histograms from a different directory than `<jobName>/Histograms/` |
| InputName                    | specify it to read fit input histograms from files with different name than `<jobName>_blabla.root` |
| OutputDir                    | specify it to write everything in a different directory, the full directory structure will be: "OutputDirName/" (if set) + jobname (can be set via a command line option 'Job') |
| WorkspaceFileName            | if specified, an external ws can be used as input for fitting (not 100% supported) |
| Suffix                       | added to file names of plots, workspace, fit results etc. (equivalent to command line option) |
| SaveSuffix                   | added to file name of histograms, for usage with hupdate (equivalent to command line option) |
| SummaryPrefix                | adds a prefix to summary and merge plots |
| ResponseMatrixName(s)        | Name(s) of the histogram for response matrix |
| ResponseMatrixFile(s)        | File path(s) of the histogram for response matrix |
| ResponseMatrixPaths(s)       | Folder path(s) of the histogram for response matrix |
| ResponseMatrixNameNominal    | Nominal histogram name |
| AcceptanceName(s)            | Name(s) of the histogram for acceptance |
| AcceptanceFile(s)            | File path(s) of the histogram for acceptance |
| AcceptancePaths(s)           | Folder path(s) of the histogram for acceptance |
| AcceptanceNameNominal        | Nominal histogram name |
| SelectionEffName(s)          | Name(s) of the histogram for selection efficiency |
| SelectionEffFile(s)          | File path(s) of the histogram for selection efficiency |
| SelectionEffPaths(s)         | Folder path(s) of the histogram for selection efficiency |
| SelectionEffNameNominal      | Nominal histogram name |
| MigrationName(s)             | Name(s) of the histogram for migration matrix |
| MigrationFile(s)             | File path(s) of the histogram for migration matrix |
| MigrationPaths(s)            | Folder path(s) of the histogram for migration matrix |
| MigrationNameNominal         | Nominal histogram name |
| UseFolderStructure           | If set to `TRUE` (default) will store the histograms produced by TRExFitter using "RegionName/SampleName/SystematicName" folder structure. This should make the retrieving of the histograms much faster in case of many histograms. If set to `FALSE` will use the old approach with no folders - needed for backward compatibility |
| RecreateBinningFiles         | If set to `TRUE` (default is `FALSE`) will tell the code to overwrite the txt files in the 'Binnings' folder that store the number of bins for each region. These numbers are needed for some of the steps when the histograms are not read (to speed up the execution). You should set this to `TRUE` whenever you change the number of bins in your config file/input. Can be called from the command line as 'RecreateBinningFiles=TRUE' |
| WorkspaceCreationType        | This option allows to control which workspaces are created during the `w` step. In general, two workspaces are needed: one for the fit (includes SRs and CRs) and one for plotting with all regions (including the VRs). The code will not run the plotting WS if there are no validation regions. The option can be used to produce only the WS for the fit (set to `FORFIT`), only for the plotting (set to `FORPLOTS`) or both WSs (set to `BOTH` - default). This option can be set via the command line. |
| **Pruning**                  | |
| PruningType                  | Can be set to `BACKGROUNDREFERENCE`, `COMBINEDREFERENCE` or `COMBINEDSIGNAL` (default is `SEPARATESAMPLE`), and pruning (both shape and norm) will be done w.r.t. background/total./signal only. The `COMBINEDSIGNAL` can be used for UNFOLDING fit. Works also when `SeparateGammas` is used. When `COMBINEDSIGNAL` is used, it is consideref for SeparateGammas, but for other NPs it reverts to `SEPARATESAMPLE.` |
| SystPruningShape             | Lower threshold to remove a shape systematic from the fit/limit (suppression is done per sample and per region) (e.g.: 0.02 for 2%). The "shape" pruning is performed by taking the alternative distribution (the up/down template) and normalizing it in each region to the same yield as the nominal distribution (just for the purpose of performing pruning). If the alternative template then differs by more than the threshold from the nominal template in any bin, the "shape" component will not be pruned. A non-prunable "shape" therefore is anything where at least one bin varies more than the threshold from the average. |
| SystPruningNorm              | Lower threshold to remove a normalisation systematic from the fit/limit (suppression is done per sample and per region) (e.g.: 0.02 for 2%) |
| SystLarge                    | All systematics above this threshold will be removed, unless `RemoveLargeSyst` is set to `FALSE`, then the systematics will be flagged in the pruning plot) (e.g. 0.4 will flag systematics that are larger than 40%). The default is -1, meaning no pruning. |
| RemoveLargeSyst              | Will prune systematics above threshold set by `SystLarge` if set to `TRUE` (default is `FALSE`). It will remove both shape and norm component, effectively removing the systematic uncertainty for a given sample. |
| RemoveSystOnEmptySample      | If set to `TRUE`, will prune systematics for samples where nominal has integral < 1e-4.  Default is `FALSE` |
| PruningShapeOption           | Can be `MAXBIN` (Default) or `KSTEST`. `MAXBIN` checks if the systematic variation has at least one bin which is different compared to the nominal (variation is >= threshold). `KSTEST` runs the Kolmogorov test (using the `X` option, a.k.a running pseudoexperiments). When using `KSTEST`, if the probability is <= (1-threshold) then the systematic is marked as having shape component. |
| ShowValidationPruning        | If set to `TRUE` will show the pruning also in validation regions. Default is `FALSE`. |
| KeepPruning                  | if set to TRUE, the first time the ws is created (option w) a Pruning.root file is created under `<jobName>/` and used for future operations to skip pruned systematics (makes operations much faster in case many syst are pruned) |
| **Affecting Fit**            | |
| IntCode                      | interpolation code (should match the one used in RooStats). Only code 4 (default) and 0 is currently supported for plotting. |
| MCstatThreshold              | by default, the MC stat uncertainty is included in the fit (and to the plots); a NP will be added for each bin with an MC stat uncertainty > this threshold (relative) if the option is set to a float (default: no threshold); can also set to NONE in order to disable MC stat uncertainty completely. If set to `NONE`, it will also disable the MC stat uncertainty from all samples with `SeparateGammas: TRUE`, effectively ignoring this option|
| MCstatConstraint             | constraint used for MC stat uncertainties, can be set to 'GAUSSIAN' or 'POISSON' (default) |
| StatOnly                     | the code ignores systematics and MC stat uncertainties from all computations (limits, significances, fit, ...); need to re-create ws in case of limit and significance |
| FixNPforStatOnly             | if set to TRUE, when running stat-only (with either of the two options) also the norm factors other than the POI are kept fixed |
| CustomAsimov                 | if set, the workspace will be created with an AsimovData built according to Sample->`AsimovReplacementFor` option (see below) instead of data. Possible to overide in commandline via  CustomAsimovOverride=dataset|
| WriteCustomAsimovToWS        | if set to TRUE, write out workspace containing custom Asimov data defined by CustomAsimov |
| GuessMCStatEmptyBins         | For bins with negative yields, the yield is corrected to 1e-06. If a stat. uncertainty on that bin was defined, it is kept. If the stat. uncertainty was however 0, then this option kicks in. If it is set to TRUE (default), the smallest stat. uncertainty from any other bin in the distribution will be used. If set to FALSE, or if all other bins have no stat. uncertainty defined, a 100% uncertainty (of 1e-06) is applied instead. |
| DecorrSysts                  | comma-separated list of systematics which you want to decorrelate from another channel (this is done by automatically attaching a suffix to the NuisanceParameter for each of them); can use wildcards |
| DecorrSuff                   | the suffix to attach when using DecorrSysts |
| SmoothMorphingTemplates      | if set to TRUE (default is FALSE), the templates used for morphing are forced to have linear dependence on the morphing parameter, bin-by-bin (plots are produced per bin, in the Morphing directory) |
| PropagateSystsForMorphing    | if set to TRUE (default is FALSE), the non-nominal templates inherit all the systematics from the nominal template; NB: the nominal template is determined by the nominal value of the norm factor in the config |
| ExcludeFromMorphing          | The specified sample is left our from the morphing (useful to do closure tests for morphing). |
| AlternativeShapeHistFactory  | For systematic uncertainties defined via a single template and then symmetrized, there are two ways of building the (normalized) `HistoSys` template that enters `HistFactory`. By default, `TRExFitter` first symmetrizes the provided template, and then normalizes both resulting templates. If this option is set to TRUE (false by default), then the order of operations is switched. `TRExFitter` will first normalize the provided template to the same yield as nominal, and then symmetrize the resulting template. This means that the templates passed to `HistFactory` are symmetric, while by default they are not completely symmetric. (Note that this does not mean that the normalization effect is dropped from the systematic, it is handled separately in `HistFactory` as an `OverallSys`. |
| ApplyGammaCorrection | If set to TRUE (default is TRUE) will apply a correction to the gammas used in "CorrelateGammasWithSample" to remove the double counting when samples come from different sources. Set to FALSE if you use generate the samples e.g. by reweighting. |
| **Cosmetics**                | |
| UseGammaPulls                | if set to TRUE (Default), the fit results in terms of gamma parameter pulls, constraints and correlations are propagated to the post-fit plots, when possible (i.e. not for validation plots of course) |
| PlotOptions                  | a set of options for plotting:<br>&nbsp; &nbsp; **YIELDS**: if set, the legend will be one-column and will include the yields; otherwise two-columns and no yields<br>&nbsp; &nbsp; **NORMSIG**: add normalised signal to plots<br>&nbsp; &nbsp; **NOSIG**: don't show signal in stack<br>&nbsp; &nbsp; **SKIPSIG**: draw uncertainty band for backgrounds, then add signal to stack<br>&nbsp; &nbsp; **OVERSIG**: overlay signal (not normalised)<br>&nbsp; &nbsp; **CHI2**: the chi2/ndf and chi2 prob will be printed on each plot, provided that the option GetChi2 is set<br>&nbsp; &nbsp; **PREFITONPOSTFIT**: draw a dashed line on the postfit plot that indicates the sum of prefit background<br>&nbsp; &nbsp; **XERR**: adds the horizontal error bars on the data and the ratio plots<br>&nbsp; &nbsp; **LEFT**: forces legend entry to be left-aligned when adding yields to legend<br>&nbsp; &nbsp; **RIGHT**: forces legend entry to be right-aligned even when not adding yields to legend<br>&nbsp; &nbsp; **OPRATIO**: use kOpenCircle as marker style in ratio instead of the default kFullCircle<br>&nbsp; &nbsp; **NORATIO**: do not draw ratio pad<br>&nbsp; &nbsp; <br>&nbsp; &nbsp; **KEEPDATAERRORS**: Use the BinErrors from the histogram from the data uncertainty per bin |
| OVERSIGSCALE		       | If the option "OVERSIG" has been set in "PlotOptions", the overlaid signal histogram is scaled by a constant factor. The scale of the signal histogram remains the same pre- and post-fit, and the post-fit value of the POI is not taken into account in the plotted overlaid signal. However, note that this scale is not applied in the Summary and Merge plots.   | 
| POIUnit                      | a unit can be added to the POI, for cosmetic reasons, in case it's not a pure number. In case of more than one POI, the argument should be in the form `"name-of-poi-1":"unit-1","name-of-poi2":"unit-2"`
| PlotOptionsSummary           | the same as PlotOptions but for the summary plot (if nothing is specified, PlotOptions is used) |
| RatioYtitle                  | Label to be used on the Y-axis of the ratio plot, default is "Data/pred." |
| TableOptions                 | a set of options for tables:<br>&nbsp; &nbsp; **STANDALONE**: default! If not set, no "\begin{document}"<br>&nbsp; &nbsp; **FOOTNOTESIZE**: -> \footnotesize <br>&nbsp; &nbsp; **LANDSCAPE**: -> \begin{landscape} |
| SystControlPlots             | if set to TRUE, plots showing the shape effect of a given systematic (before and after smoothing/symmetrisation) will be produced (default: TRUE) |
| SystErrorBars                | TRUE by default, add stat error bars to syst variations in syst plots, set to FALSE to disable |
| SystDataPlots                | if set to TRUE, plots showing the shape effect of a given systematic (before and after smoothing/symmetrisation) on top of the nominal sum of samples will be produced. Data are then plotted in both the upper frame and the ratio. |
| CorrelationThreshold         | Threshold used to draw the correlation matrix (only systematics with at least one correlation larger than than draw) (0.05:5%) |
| SignalRegionsPlot            | list of regions to put in SignalRegionsPlot and PieChartPlots; use "EMPTY" to put an empty entry, "ENDL" to specify end of line. This specifies the order of regions plotted in signal region S/B plots and pie chart plots, as well as number of regions per row. |
| LumiLabel                    | label for luminosity to be put on plots |
| CmeLabel                     | label for center-of-mass energy to be put on plots |
| RankingMaxNP                 | max number of NP to show in ranking plot |
| RankingPlot                  | NP categories in gammas or systs, if set to Systs(Gammas) then plot only systs(Gammas) in ranking, default produce plot for systs+gammas, can also set to all to have the 3 plots. |
| PlotLabel                    | to specify Internal, Preliminary, etc... If set to `none` the whole label will be removed, if set to `empty`, only the plot label will be added (publication style) |
| CleanTables                  | if set to TRUE, a cleaned version of the tex tables is created (basically removing the "#") - to be expanded |
| SystCategoryTables           | if set to TRUE, additional syst tables with systematics grouped by category are created |
| SummaryPlotYmax              | if set, it will force the summary plot to use this value as max y-maxis value |
| SummaryPlotYmin              | if set, it will force the summary plot to use this value as min y-maxis value |
| SummaryLogY                  | Can be set to `TRUE` (default) or `FALSE`, controls the use of logarithmic scale on Y axis for summary plots |
| RatioYmax                    | if set, it will specify the max of the range of the ratio plots |
| RatioYmin                    | if set, it will specify the min of the range of the ratio plots |
| RatioYmaxPostFit             | if set, it will specify the max of the range of the ratio plots, for post-fit only |
| RatioYminPostFit             | if set, it will specify the min of the range of the ratio plots, for post-fit only |
| GetChi2                      | if set to TRUE (or STAT+SYST), for pre- and post-fit plots the extended chi2 test is done, and results are printed on the screen for each plot when running d and/or p; can be set to STAT (or STAT-ONLY) for stat-only chi2 |
| SummaryPlotRegions           | list of regions to be shown in summary plot (useful to specify a custom order) |
| DoSummaryPlot                | if set to FALSE, no summary plot is created |
| DoMergedPlot                 | if set to TRUE, a merged plot of all the region groups specified with the RegionGroups option is created |
| DoTables                     | if set to FALSE, no tables are created |
| DoSignalRegionsPlot          | if set to FALSE, no signal regions plot is created |
| DoPieChartPlot               | if set to FALSE, no background composition pie-chart plot is created |
| DoSystNormalizationPlots     | Set to `FALSE` to disable the normalization summary plot that is produced during the `w` step |
| RegionGroups                 | groups specified here will cause additional yield tables to be created per group, and also merged plots per group if DoMergedPlot is set to TRUE |
| SummaryPlotLabels            | DEPRECATED - labels to be used per region group in summary plot (only if FourTopStyle is set) |
| SummaryPlotValidationRegions | regions to be included in validation region summary plot (default: all) |
| SummaryPlotValidationLabels  | DEPRECATED - labels to be used per set of regions in validation-region summary plot (only if FourTopStyle is set) |
| UseGammasForCorr             | If set to `TRUE` will add gammas into correlation matrix plot. Default is `FALSE` |
| UsePDGRounding               | If set to `TRUE` will use PDG rounding to yield tables (both .txt and .tex) |
| UsePDGRoundingTxt            | If set to `TRUE` will use PDG rounding to yield tables (only .txt) |
| UsePDGRoundingTex            | If set to `TRUE` will use PDG rounding to yield tables (only .tex) |
| PrePostFitCanvasSize         | Set width and height for canvas for pre/post-fit plots  |
| POIPrecision                 | Integer value N, N >=1 and N <=5. Will tell the code to use N decimal places for norm factor mean value and uncertainty. Default is 2 |
| RankingPOIName               | Custom name for the POI for ranking plots. Comma separated list. The number and order must match the POI setting. Default is `#mu` |
| RankingPOIAxisScale          | Order of magnitude of the scale for the POI axis for ranking plots. Comma separated list. The number and order must match the POI setting. Default is 1.0 |
| RankingUpperAxisNdivision    | Standard ROOT Ndivision option for upper axis for ranking plots. Comma separated list. The number and order must match the POI setting. Default is 510 |
| SummaryCanvasSize            | Set width and height for canvas for summary plots  |
| MergeCanvasSize              | Set width and height for canvas for merged plots  |
| PieChartCanvasSize           | Set width and height for canvas for pie chart plots  |
| NPRankingCanvasSize          | Set width and height for canvas for NP ranking plot  |
| LabelX                       | Custom X position for Plot label and others on Data/MC plots. |
| LabelY                       | Custom Y position for Plot label and others on Data/MC plots. |
| LegendX1                     | Custom Legend X1 position for Plot label and others on Data/MC plots. |
| LegendX2                     | Custom Legend X2 position for Plot label and others on Data/MC plots. |
| LegendY                      | Custom Legend Y top position for Plot label and others on Data/MC plots. |
| LabelXSummary                | Same as LabelX but for Summary plot. |
| LabelYSummary                | Same as LabelY but for Summary plot. |
| LegendX1Summary              | Same as LegendX1 but for Summary plot. |
| LegendX2Summary              | Same as LegendX2 but for Summary plot. |
| LegendYSummary               | Same as LegendY but for Summary plot. |
| LabelXMerge                  | Same as LabelX but for Merged plot. |
| LabelYMerge                  | Same as LabelY but for Merged plot. |
| LegendX1Merge                | Same as LegendX1 but for Merged plot. |
| LegendX2Merge                | Same as LegendX2 but for Merged plot. |
| LegendYMerge                 | Same as LegendY but for Merged plot. |
| LegendNColumns               | Number of columns in Legend for Data/MC plots. Only works when PlotOptions YIELDS is NOT used. |
| LegendNColumnsSummary        | Same as LegendNColumns but for Summary plot. |
| LegendNColumnsMerge          | Same as LegendNColumns but for Merged plot. |
| ReorderNPs                   | If set to TRUE, fit results will show NPs and norm factors ordered according to how they appear in the config file. |
| RatioType                    | Can be used to specify what to show in the ratio pad in the Data vs. MC plots. Can be set to "DATAOVERMC" (default), "DATAOVERBKG", "SOVERB", "SOVERSQRT(B)", "SOVERSQRT(S+B)", "DATAOVERBWITHS" (i.e. showing Data/B as for "DATAOVERBKG", but with (S+B)/B overlayed). |
| AddAliases                   | List of semicolon separated `alias:variable` pairs to setup some variables as alias. Long expressions can be cumulate with this setup into shorter aliases to avoid a possible ROOT crash during the ntuple reads. This option must be used in quote e.g. `"sum_pt:pt[0]+Alt$(pt[1],0);func:MyFunc(pt,eta,phi,e)"`|
| UnfoldingShowStatOnlyError   | If set to `TRUE` (default is `FALSE`), will add stat-only error band on the unfolded plots. *Requires to run StatOnlyFit=TRUE* to get the stat only results. When Using `StatOnlyFit=TRUE`, this option defaults to `TRUE`.|
| UnfoldingShowUncertaintyBreakdown   | If set to `TRUE` (default is `FALSE`), when running an UNFOLDING fit, this will produce a histogram visualising the grouped impact. It is produced during `GroupedImpact=combine` step. |
| UnfoldingUncertaintyBreakdownTotal | If set to `TRUE` (default is `TRUE`), will show the total uncertainty when `UnfoldingShowUncertaintyBreakdown` is set. When set to `FALSE` will only show total systematics instead of total (stat+syst) uncertainty. |
| NoPrePostFitLabel            | If set to `TRUE` (default is `FALSE`), will remove the "Pre-Fit" and "Post-fit" labels from the plots. |
| **Blinding**                 | |
| BlindingThreshold            | blind bins when S/B is greater than this threshold, use the `BlindingType` option for other definitions than just S/B. Does NOT impact the fit, i.e. the data points will be used in the fit, only the output plots will be blinded. |
| BlindingType                 | how to calculate the quantity to determine blinding, options are SOVERB (for S/B), SOVERSPLUSB(for S/(S+B)), SOVERSQRTB (for S/sqrt(B)) and SOVERSQRTSPLUSB (for S/sqrt(S+B)), default is SOVERB |
| KeepPrefitBlindedBins        | if set to TRUE pre-fit blinding is kept in post-fit plots |
| HideNP                       | comma-separated list of nuisance parameters to be excluded from pull plots and correlation matrix |
| BlindSRs                     | If set, all SRs are forced to have DataType = ASIMOV. This impacts the fit results! |
| SeparationPlot               | list of comma separated samples to add in the separation plot (option "a"). |
| HEPDataFormat                | If set to TRUE (default is FALSE), will produce outputs in HEPData format |
| UseHEPDataRounding           | If set to TRUE (default is FALSE), will apply rounding the HEPData values and errors |
| UheppFormat                  | If set to TRUE (default is FALSE), will produce plots in Uhepp format |
| CombinerFormat               | If set to TRUE (default is FALSE), will produce outputs in Combiner yaml format when running `Ranking=plot` |


### `Fit` block settings
| **Option** | **Function** |
| ---------- | ------------ |
| FitType                      | can be SPLUSB (default) or BONLY to fit under the s+b or the b-only hypothesis. Use UNFOLDING for unfolding. Use EFT for Effective Field Theory.|
| FitRegion                    | can be CRSR (default) or CRONLY to fit considering both signal and control regions in the fit, or only control regions |
| EFTOrder                     | can be ALL (default) or LIN to fit only the linear-terms on the EFT.  The paramterisation will always calculate all terms, but for LIN the Nuisance Parameters will only consider the linear terms in the fit.
| FitBlind                     | specify is real data or Asimov data should be used in the fit (TRUE or FALSE). By default, fit are NOT blind. |
| POIAsimov                    | value of the parameter of interest in the AsimovDataset used in the fit. Syntax: POIAsimov: POI1@1.0,POI2@2.0,POI@-2.0 |
| NPValues                     | values of the nuisance parameters used to build the Asimov. Coma-separated list of NP:value (e.g. alpha_ttbarbb_XS:1,alpha_ttbarbcc_XS:1.5). NB: if this is set, no mixed fit is performed in case of a mixture of regions with DataType=DATA and =ASIMOV (see Region->DataType option). |
| FixNPs                       | values of the nuisance parameters used to be fixed in the fit. Coma-separated list of NP:value (e.g. alpha_ttbarbb_XS:1,alpha_ttbarbcc_XS:1.5), currently only implemented for the `f` step |
| doLHscan                     | comma separated list of names of the POI or NP from which you want to produce the likelihood scan, if first element of the list is "all" then all systematics are profiled |
| do2DLHscan                   | produces 2D likelihood scan between the chosen parameters. Syntax: "paramX1,paramY1:param X2,paramY2". Warning takes long time. You can reduce the number of steps via `LHscanSteps`. Alternatively you can split up the 2D scan in slices with `Parallel2Dscan` |
| doImpactscan                 | creates scan of the impact of a nuisance parameter on a POI. Syntax: "NP1,POI1:NP2,POI2". Scan range and steps can be set via LHscan settings |
| LHscanMin                    | minimum value for the LH scan on x-axis (default is Norm min). This also effect the x-axis in a 2D scan |
| LHscanMax                    | maximum value for the LH scan on x-axis (default is Norm max). This also effect the x-axis in a 2D scan |
| LHscanSteps                  | number of steps on the LH scan (default is 30). Value has to be between 3 and 500. This also effect the x-axis in a 2D scan ||
| LHscanMinY                   | minimum value for the 2D-LH scan on y-axis (default it Norm min) |
| LHscanMaxY                   | maximum value for the 2D-LH scan on y-axis (default is Norm max) |
| LHscanStepsY                 | number of steps on the LH scan in y-direction (default is 30, but if not specified it uses LHscanSteps) |
| UseMinos                     | comma separated list of names of the POI and/or NP for which you want to calculate the MINOS errors, if first element of the list is "all" then the MINOS errors is calculated for all systematics and POIs |
| SetRandomInitialNPval        | useful to set this to >0 (e.g. 0.1) to help convergence of Asimov fits |
| SetRandomInitialNPvalSeed    | seed used to determine initial NP settings in minimization process if SetRandomInitialNPval option is enabled |
| NumCPU                       | specify the number of CPU to use for the minimization (default = 1) |
| StatOnlyFit                  | if specified, the fit will keep fixed all the NP to the latest fit result, and the fit results will be saved with the `_statOnly` suffix (also possible to use it from command line) |
| DoNonProfileFit              | if set to TRUE (default is FALSE), instead of the fit profiling the systematics, a set of stat-only fits will be performed, on an Asimov data-set created with one syst variation at a time |
| FitToys                      | if set to N > 0, N toys are generated and fitted |
| ToysHistoNbins               | If FitToys is used, set number of bins for toys histogram output |
| ToysSeed                     | Set initial seed for the toys generation. Useful for generation of multiple independent parallel toys jobs, the outputs of which should be combined later by the user. Default is 1234. NOTE: Parallel jobs will each use a range of seeds from (ToySeed)->(ToySeed+NToys). Each job must therefore use a unique seed starting beyond the range of the previous job - otherwise the toys will statistically overlap. |
| ToysStatOutput               | If set to `TRUE` (default is `FALSE`) AND if ToysOnlyStatFluctuation is `TRUE`, the uncertainties of from the toys will be used to create the statOnly.txt file in Fits/ folder. This is useful when using unfolding with regularization |
| TemplateInterpolationOption  | Option only for morphing, tells the code which interpolation between the templates is used. Three possible options are available: LINEAR(default)/SMOOTHLINEAR/SQUAREROOT. All of these options basically use linear interpolation but SMOOTHLINEAR approximates it by integral of hyperbolic tangent and SQUAREROOT approximates it by $\sqrt{x^2+\epsilon}$ to achieve smooth transitions (first derivative) between the templates |
| BlindedParameters            | A comma separated list of POI/NPs that will be written as a hexadecimal number so it is not easy to read to not accidentally unblind. When at least one parameter is set the console output of the minimization is removed.
| NonProfileFitSystThreshold   | When performing a NonProfileFit, systematics are not added to total if smaller than this threshold |
| NPValuesFromFitResults       | If set to a valid path pointing to a fit-result text file, the NPValues for Asimov-data creation will be read from it |
| FitResultsRootFile           | Path to the ROOT file with the post-fit results to be used for plotting/tables. Can also be passed as a command line option |
| InjectGlobalObservables      | If set to TRUE (default is FALSE), and if NPValues or NPValuesFromFitResults are set, also the global observables are shifted in the Likelihood according to the parameter values |
| FitStrategy                  | Set Minuit2 fitting strategy, can be: 0, 1, 2 or 3. If negative value is set the default is used (1) |
| BinnedLikelihoodOptimization | Can be set to TRUE or FALSE (default). If se to TRUE, will use the `BinnedLikelihood` optimisation of RooFit that has significant speed improvements, but results in less stable correlation matrix computation |
| UsePOISinRanking | If set to `TRUE` (default is `FALSE`) will include POIs as NPs in the ranking |
| ShiftGlobalObservablesInRanking | If set to `TRUE` (default is `FALSE`) will run ranking by shifting the global observables instead of shifting and fixing a nuisance parameter |
| UseHesseBeforeMigrad | If set to `TRUE` (default is `FALSE`) will run hesse() method before migrad, this can help with convergence in some cases |
| UseNLLwithoutOffsetInLHscan | If set to `TRUE` (default) will use NLL values that dont use offset subtraction in the internal Likelihood object. Quoting from the ROOT documentation: "(if set to true) Offset likelihood by initial value (so that starting value of FCN in minuit is zero). This can improve numeric stability in simultaneous fits with components with large likelihood values" |
| DataWeighted | If set to `TRUE` (default is `FALSE`), the code will modify all histograms (data and prediction) by scaling them bin-wise by N_Data/uncertainty_Data^2. This allows to use the current model (likelihood) even when weighted data are used (the do not follow Poisson ditribution if they are weighted) as the uncertainty of the modified data histograms is sqrt(N). Only the histograms entering the fit are affected. Note that this is valid only in the Gaussian approximation (approximately > 10 events in each bin). |
| Parallel2Dscan              | If set to TRUE (default is FALSE), will run only slice of LH2D scan in x-direction can be used for parallelization of the code |
| Parallel2DscanStep          | Define which step of the parallelized 2D scan should be performed (has to be an integer between 0 and LHscanSteps-1. |
| RegularizationType          | Only for Unfolding fit. Can be set to `0` (default, bin-by-bin constraint terms), `1` (discretized second derivative constraint), `2` for the fourth derivative, `3` for the sixth derivative or `4` for eighth derivative; it is effective only if `Tau` is specified as well, otherwise no regularization is applied |
| MultiStageFit               | If set to `TRUE` (default is `FALSE`), the fit will be run first with a reduced set of parameters, all gammas as well as some "small" NPs will be removed (see NPCutOff). Then the result of this fit will be fed into another fit with all parameters. This can speed up the fit for very comples workspaces as the fit with all paramers would not have to iterate that much. |
| NPCutOff                    | Specify a fraction of NPs to be excluded from the first stage fit if the 'MultiStageFit' option is used. The NPs are ordered based on their largest impact on shape/normalisation. Note that the list of the NPs is created when running the pruning e.g. during the w step. The file is called NPorder.txt and it is used then in the fit to decide which NPs to fix. |
| UseRegularBinning           | When set to `TRUE` (default is `FALSE`), the workspace (and the fit) will use the regular binning by modifying the input binning. This is needed for ROOT versions version < 6.26 as non-uniform binning was not supported in the earlier versions. |
| ErrorSigma                  | Value (in sigmas) used in the fit as an uncertainty on the parameters. Set to 1 by default. |
| RankingNPfraction           | Value between 0 and 1, gives the fraction of the NPs to be used for ranking based on the highest correlations with the POIs. This is relevant when running all NPs in one job. |
| UseHesse                    | Can be set to `TRUE` (default) or `FALSE`. Tells the code to use hesse() call in the minimisation during the `f` step |
| FitBootstrappedData         | If set to `TRUE`, default is `FALSE`, the code will run fits on the provided bootstrapped data with all NPs fixed to their fitted values from the fit to real data. This can also be set from the command line. |
| MaximumNumberFCNcalls       | Maximum number of function calls during minimisation. If set to negative value (default) 500 x N will be used for N < 100 (RooFit default) and 5 x N^2 for N > 100, where N is the number of the free parameters in the fit. |
| ToleranceScale              | Value to be used to scale the default tolerance (set to 0.01) for the fit minimisation. The default is 1, i.e. the default tolerance is used. |
| ToysNpValuesFile            | Path to the txt file with the results. If set, when running toys in the `f` step, the code will read the fitted values and run the toys around the fitted values (the global observables will be shifted to the values from the txt file). |
| ErrorDecomposition          | If set to `TRUE` (default) total error decomposition into stat and syst is printed, and NP-by-NP brreakdown is written to file, for each POI. This decomposition is calculated based on the covariance matrix from the fit. The full breakdown of impacts is saved to txt file (one per POI, inside the `Fits/` directory) with the format "component symmetrized-impact impact-up impact-down" |
| UseModularL                 | If set to `TRUE` (default is `FALSE`) the likelihood minimisation will use the RooFit::ModularL option that allows for a true multi-processing for the gradient calculation thus making the minimisation more efficient when using multiple CPUs |
| FitToysRandomInitialNormFactorValues | Allows to set random initial values for the NormFactors during the toys fitting (in the `f` step). This might be needed for fits with multiple minima, e.g. EFT fit. Syntax: comma separated list of `normFactorName:minimum:maximum`, where `normFactorName` is the name of the NF to be randomised, `minimum` and `maximum` are the values to be used in the random uniform generation for the starting points. E.g. `ctg:-1:1,ctW:-0.5:0.5` |
| FitToysLHscanCondition | Allows to run LH scan for a toy dataset falling into some range of the fitted values during the toys fitting (in the `f` step). Syntax: comma separated list of `normFactorName:minimum:maximum`, where `normFactorName` is the name of the NF to be randomised, `minimum` and `maximum` are the values where the given toys should fall. Will run the LH scan only on the first "hit". E.g. `ctg:-1:1,ctW:-0.5:0.5` |
| AddNFsToPOIs                | If set to `TRUE` (default is `FALSE`), will add all NormFactors as parameters of interest. Can also be set via command line option  |
| ToysLHScanForAll            | If set to `TRUE` (default is `FALSE`), will run LHscan for all POIs for all toys (this can be very slow!). No plots will be produced, but the results will be stored in a ROOT file in the `LHoodPlots/` folder |
| ToysOnlyStatFluctuation     | If set to `TRUE` (default is `FALSE`), when generating the toys, only the statistical fluctuations will be considered and not the systematic ucnertainties. The fit for each toy will use the full model. To run StatOnly toys with StatOnly fits, generate StatOnly workspace and run the toys |
| NLLOffset		      | Set the likelihood offsetting mode. Allowed values are: `INITIAL` (default), which offsets the likelihood by its initial value, `BIN`, which applies a bin-by-bin offset with a template histogram model based on the obersved data, or `NONE`. Refer to `RooFit::RooAbsPdf::createNLL()` documentation for more information. |

### `Limit` block settings
| **Option** | **Function** |
| ---------- | ------------ |
| LimitType                    | can be ASYMPTOTIC (default) or TOYS (uses WS as in the 'f' step) |
| POI                          | Specifies which POI to use for the limit. If nothing is set, the first POI defined under Job will be used |
| LimitBlind                   | can be TRUE or FALSE (TRUE means that ALL regions are blinded) |
| SignalInjection              | if set to TRUE, expected signal with signal injection is evaluated |
| SignalInjectionValue         | Value for the injected signal |
| ParamName                    | Name for the parameter in the output ROOT file |
| ParamValue                   | Value of the parameter in the output file (e.g. 172.5 for top mass) |
| OutputPrefixName             | Prefix for the output ROOT file |
| ConfidenceLevel              | Confidence level for the CLs. Default is 0.95 |
| SplusBToys                   | Only for limit type `TOYS`. Set the number of toys for SplusB |
| BonlyToys                    | Only for limit type `TOYS`. Set the number of toys for Bonly |
| ScanSteps                    | Only for limit type `TOYS`. Number of steps for limit scanning |
| ScanMin                      | Only for limit type `TOYS`. Min for limit scanning |
| ScanMax                      | Only for limit type `TOYS`. Max for limit scanning |
| ToysSeed                     | Only for limit type `TOYS`. Set initial seed for the toys generation. Useful for generation of multiple independent paralel toys jobs, the outputs of which should be combined later by the user. Default is 1234 |
| LimitPlot                    | Only for limit type `TOYS`. If set to `TRUE` (default) will produce brazilian-style plot in the Limits/ folder |
| LimitFile                    | Only for limit type `TOYS`. If set to `TRUE` (default) will produce ROOT file in the Limits/ folder with information per point |
| FitStrategy                  | Set Minuit2 Hesse strategy for limit extraction, can be: 0, 1, 2 or 3. The default is 1 (No `Hesse`). Accuracy and computrational cost increase with this value. |

### `Significance` block settings
| **Option** | **Function** |
| ---------- | ------------ |
| SignificanceType             | can be ASYMPTOTIC (default) or TOYS (uses WS as in the `f` step). |
| SignificanceBlind            | can be TRUE or FALSE (TRUE means that ALL regions are blinded) |
| POI                          | Specifies which POI to use for the significance. If nothing is set, the first POI defined under Job will be used |
| POIAsimov                    | value of the POI to inject in the Asimov dataset in SignificanceBlind is set to TRUE |
| ParamName                    | Name for the parameter in the output ROOT file |
| ParamValue                   | Value of the parameter in the output file (e.g. 172.5 for top mass) |
| OutputPrefixName             | Prefix for the output ROOT file |
| SplusBToys                   | Only for significance type `TOYS`. Set the number of toys for SplusB. Default value is 0 as this is not needed for significance, it is only useful for plots for comparison |
| BonlyToys                    | Only for significance type `TOYS`. Set the number of background-only toys |
| ToysSeed                     | Seed for the random numbers in case of TOYS type |
| SignificancePlot             | If set to FALSE (default is TRUE) will disable plotting of the significance plot in case of TOYS type |


### `Options` block settings
additional options, accepting only float as arguments - useful for adding your functionalities & flags in a quick way, since they need minimal changes in the code ...

| **Option** | **Function** |
| ---------- | ------------ |
| LogSignalRegionPlot         | user-defined variable to produce plots with log scaled y-axis. Default is 0.0 (no) |
| LogXSignalRegionPlot        | user-defined variable to produce plots with log scaled x-axis. Default is 0.0 (no) |
| MergeLogY                   | Relevant if `DoMergedPlot` is TRUE: if set to > 0, y axis will be log in merged plot |
| MergeLogYmin                | Relevant if `DoMergedPlot` is TRUE: to set the minimum of the y axis |
| MergeUniqueY                | Relevant if `DoMergedPlot` is TRUE: if set to > 0, each section of the merged plot will have the same y axis - otherwise each plot is rescaled to fit the canvas |
| MergeYfrac                  | Relevant if `DoMergedPlot` is TRUE: to be used to adjust the vertical posizion of the region labels  |
| MergeYmaxScale              | Relevant if `DoMergedPlot` is TRUE: to be used to adjust the maximum y |
| MergeFixLastBinWidth        | Relevant if `DoMergedPlot` is TRUE: if set to > 0, the last bin of each region will have the same size as the next-to-last |
| MergeRegionLabelAlign       | Relevant if `DoMergedPlot` is TRUE: alignment for the region labels in each section (1=left, 2=center, 3=right - default = center) |



### `Region` block settings
| **Option** | **Function** |
| ---------- | ------------ |
| VariableTitle                | it's the label which will be displayed on the x-axis in the plots |
| Label                        | it's the label which will be showed on the plots and specifies which region is shown, if 'NONE' is set, no label will be shown |
| ResponseMatrixFile(s)        | same as for Job but for Region |
| ResponseMatrixName(s)        | same as for Job but for Region |
| ResponseMatrixPath(s)        | same as for Job but for Region |
| AcceptanceFile(s)            | same as for Job but for Region |
| AcceptanceName(s)            | same as for Job but for Region |
| AcceptancePath(s)            | same as for Job but for Region |
| SelectionEffFile(s)          | same as for Job but for Region |
| SelectionEffName(s)          | same as for Job but for Region |
| SelectionEffPath(s)          | same as for Job but for Region |
| MigrationEffFile(s)          | same as for Job but for Region |
| MigrationEffName(s)          | same as for Job but for Region |
| MigrationEffPath(s)          | same as for Job but for Region |
| TexLabel                     | label for tex files |
| ShortLabel                   | same as above, but a shorter version for plots with smaller available place |
| LumiLabel                    | label for luminosity to be put on plots |
| CmeLabel                     | label for center-of-mass energy to be put on plots |
| LogScale                     | set it to TRUE to have log-scale when plotting this region |
| LogScaleX                    | set it to TRUE to have log-scale on the X axis when plotting this region |
| HistoFile(s)                 | only for option HIST, the file name (or names, comma-separated) to be used |
| HistoName(s)                 | only for option HIST, the histogram name (or names, comma-separated) to be used |
| HistoPathSuff(s)             | only for option HIST, the path suffix (or suffixes, comma-separated) where to find the histogram files for this region |
| Variable                     | only for option NTUP, the variable (or expression) inside the ntuple to plot can define a variable as X|Y to do the correlation plot between X and Y |
| VariableForSample            | only for option NTUP, allows to set exceptions for Variable. This is a very useful feature when using TRF only in some samples. Comma-separated list of sample:variable (e.g. wjets:met_met/1e3,zjets:Mbbb/1e). |
| Selection                    | only for option NTUP, the selection done on the ntuple for this region |
| NtupleName(s)                | only for option NTUP, the name (or names, comma-separated) of the tree for this region |
| NtupleFile(s)                | only for option NTUP, the file (or files, comma-separated) of the tree for this region |
| NtuplePathSuff(s)            | only for option NTUP, the path suffix (or suffixes, comma-separated) where to find the ntuple files for this region |
| MCweight                     | only for option NTUP, the additional weight used in this region (for MC samples only) |
| Rebin                        | if specified, the histograms will be rebinned merging N bins together, where N is the argument (int) |
| Binning                      | if specified, the histograms will be binned according to the new binning specified, in the form of `0,10,20,50,100`. The parameter `AutoBin` allows to use algorithms to define the binning. Example - `Binning: "AutoBin","TransfoD",5.,6.` (`TransfoF` also available, `5.` and `6.` are parameters of the transformation; `TransfoJ` takes three parameters). A popular setting is `TransfoD` with both parameters set to the same value; the amount of bins used is equal to the sum of both parameters. If used in background region and zSig!=0 (first parameter, =0 gives flat background) then need a comma separated list of backgrounds to use instead of signal to compute the binning. More information about the automatic binning algorithms is found in the [FAQ](faq.md). |
| Rebinning                    | if specified, the histograms will be rebinned according to the new binning specified, in the form of `0,10,20,50,100`. Differently from the Binning option, this one performs the rebinning after the original histograms are created. This means that this option can changed (or removed) and then rerun the `b` step without the need to rerun the `h` or `n` steps (i.e. standard TH1::Rebin method). |
| BinWidth                     | if specified, two things are done: this number is used to decorate the y axis label and the bin content is scaled for bins with a bin width different from this number |
| BinLabels                    | if specified, bin labels are set according to provided comma separated list (list length must be equal to number of bins) |
| BinDividers                  | if specified, vertical lines are drawn at low edges of bins set according to provided comma separated list |
| RangeLabels                  | if specified under the form like `"Region 1","Region 2"` and BinDividers is set, labels will be drawn at the first bin and those defined by BinDividers |
| BinTickMarks                 | if specified under the form like `1,9,17,19`, tick marks on the X-axis will be put only at the low edges of the specified bin numbers; the minimal value is 1, the maximal value is Nbins+1, the list should be sorted |
| BinTickMarksLabels           | if specified under the form like `"0.29","1.37","","3.46"`, the customised X-axis tick marks setup using the `BinTickMarks` option will have labels set using this listy of string; the list should be of the same size as BinTickMarks |
| Type                         | can be SIGNAL, CONTROL or VALIDATION; used depending on Fit->FitType; if VALIDATION is set, the region is never fitted; default is SIGNAL |
| DataType                     | ASIMOV or DATA. Is ASIMOV is set in some of the regions and DATA in some other ones, limits, significance and final fit are computed without taking into account the data in this region, but creating a modified Asimov data-set through a projection of the fit performed in the regions with DATA only. NB: this "Mixed fit" feature only works if no NPValues option is set (see Fit->NPValues). |
| Ymax                         | if set, it will force the plot to use this value as max y-maxis value |
| Ymin                         | if set, it will force the plot to use this value as min y-maxis value |
| RatioYmax                    | if set, it will specify the max of the range of the ratio plot for this region only |
| RatioYmin                    | if set, it will specify the min of the range of the ratio plot for this region only |
| RatioYmaxPostFit             | if set, it will specify the max of the range of the ratio plot for this region only, for post-fit only |
| RatioYminPostFit             | if set, it will specify the min of the range of the ratio plot for this region only, for post-fit only |
| AutomaticDropBins            | Set this to TRUE to automatically drop bins above the `BlindingThreshold` from the fit. Default setting is FALSE, and use of `DropBins` also sets this option to FALSE. When FALSE, the bins will only be visually blinded if specified in `BlindBins`, and they will enter the fit. Make sure to set `KeepPrefitBlindedBins` to TRUE to also have post-fit plot blinded.|
| DropBins                     | A comma-separated list of bins which will be dropped from the fit. A copy of the original histogram will be created without the dropped bins, which will be used for the fit. The bins will *not* be visually blinded, unless specified in `BlindBins`. |
| BlindBins                    | A comma-separated list of bins which will be visually blinded. The bins will enter the fit, unless dropped by `DropBins` or `AutomaticDropBins`.
| Group                        | if specified, regions of the same group appear together in several places, see RegionGroups option |
| YaxisTitle                   | title of y-axis used for plots of the region |
| YmaxScale                    | scales range of y-axis (default: 2.0, meaning the maximum axis value is twice the largest yield in any bin) |
| Ymax                         | maximum value on y-axis |
| SkipSmoothing                | if smoothing of nominal samples is used, this option can be used to disable smoothing per region (default: FALSE) |
| XaxisRange                   | Manually call 'SetRangeUser()' on X axis. Needs two parameters(floats): min,max |
| NumberOfRecoBins             | Number of reco bins in this region when Unfolding is used |
| IsBinOfRegion                | can be set in order to declare this region as corresponding to a certain bin of another region (to be set as VALIDATION region and to be declared previously in the config file); in this way, one can perform a two-dimensional fit, by keeping the systematic smoothing in both directions: for each systematic, the smoothing applied to the VALIDATION region indicated will be propagated to the overall part of the systematic variation in this region; syntax: "region-name":binNmbr (NB: bin numbering here starts at 1 due to technical reasons) |
| RandomNFscale                | Can be set to generate a random number that will be used instead of the nominal value when making the pre-fit plots. This can be used to blind the prefit plots to the given POI. Syntax is: "nameOfThePoi1:min:max,nameOfThePoi2:min:max", e.g. `RandomNFscale: topWidth:1.8:1.9,ttbarXsec:0.95:1.05` |
| DrawDataMinusBkg             | Can be set to `NONE` (default), `ERRONSIGNAL` or `ERRONBKG`. When set to `ERRONSIGNAL` or `ERRONBKG`, the code will produce a data - background plot comparing the signal only prediction with the background-only total uncertainty band. For `ERRONSIGNAL` the error band is centered around the signal, while for `ERRONBKG` the error band is centered around 0 (background - background). |
| PruningPlotSamples           | Comma separated list of samples to be used for the pruning plot for the given region. By default, all samples are used. |
| TransfoErr                   | Using a given error of bin to implement a new bin in transformation. Default set to 10 (not used). Redefine default in TranformationF to 0.1 that was hardcoded. |
| PlotSubdir                   | Subdirectory of the main plot directory to be used for output plots for this region. If unset, plots are written to the main directory. |


### `Sample` block settings
| **Option** | **Function** |
| ---------- | ------------ |
| Type                         | can be SIGNAL, BACKGROUND, DATA, GHOST and BOOTSTRAPDATA; default is BACKGROUND; GHOST means: no syst, not drawn, not propagated to workspace |
| Title                        | title shown on the legends |
| TexTitle                     | title shown on tex tables |
| Group                        | if specified, sample will be grouped with other samples with same group and this label will be used in plots |
| HistoName(s)                 | valid only for option HIST; name(s) of histogram to read |
| HistoFile(s)                 | valid only for option HIST; which root file(s) to read (excluding the suffix ".root"); this will be combined with Fit->HistoPath to build the full path |
| HistoPath(s)                 | valid only for option HIST; it's the path(s) where the input root files containing the histograms are stored |
| HistoNameSuff(s)             | valid only for option HIST; suffix(es) for the name of histogram(s) to read |
| HistoFileSuff(s)             | valid only for option HIST; suffix(es) for the file name of histogram(s) to read |
| HistoPathSuff(s)             | valid only for option HIST; suffix(es) for the path of histogram(s) to read |
| NtupleName(s)                | valid only for option NTUP; name(s) of tree to read |
| NtupleFile(s)                | valid only for option NTUP; it's the file name(s) where the input ntuples are stored. UNIX-style globbing supported on UNIX-systems (not Windows) |
| NtuplePath(s)                | valid only for option NTUP; it's the path(s) where the input root files containing the ntuples are stored. UNIX-style globbing supported on UNIX-systems (not Windows) |
| NtupleNameSuff(s)            | valid only for option NTUP; suffix(es) for the name of tree to read |
| NtupleFileSuff(s)            | valid only for option NTUP; suffix(es) for the file name(s) of tree to read |
| NtuplePathSuff(s)            | valid only for option NTUP; suffix(es) for the path(s) of tree to read |
| FillColor                    | histogram fill color (not valid for data) |
| FillColorRGB                 | histogram fill color in RGB (not valid for data). This expects a triplet of RGB values between 0 and 255, e.g. `255,0,0`. If set, the FillColor option is ignored. |
| LineColor                    | histogram line color |
| LineColorRGB                 | histogram line color in RGB. This expects a triplet of RGB values between 0 and 255, e.g. `255,0,0`. If set, the LineColor option is ignored. |
| NormFactor                   | NormalisationFactor (free parameter in the fit); in the format \<name\>,nominal,min,max |
| ShapeFactor                  | ShapeFactor added |
| NormalizedByTheory           | set it to FALSE for data-driven backgrounds (MCweight, Lumi and LumiScale from Job and Region will be ignored) |
| MCweight                     | only for option NTUP, the additional weight used in this sample |
| Selection                    | valid only for option NTUP; additional selection for this region |
| Regions                      | set this to have the sample only in some regions |
| Exclude                      | set this to exclude the sample in some regions |
| LumiScale(s)                 | set this to scale the sample by a number; if more numbers are set, use a different one for each file / name / path... |
| IgnoreSelection              | if set to `TRUE`, selection from Job and Region will be ignored. If set to a string, that particular substring will be ignored from the selection string |
| IgnoreWeight                 | if set to `TRUE`, weights from Job and Region will be ignored. If set to a string, that particular substring will be ignored from the weight string |
| UseMCstat                    | if set to FALSE, makes the fitter ignore the stat uncertainty for this sample |
| UseSystematics               | has to be set to TRUE to allow systematics on the GHOST samples |
| MultiplyBy                   | if specified, each sample hist is multiplied bin-by-bin by another sample hist, in each of the regions |
| DivideBy                     | if specified, each sample hist is divided bin-by-bin by another sample hist, in each of the regions |
| AddSample(s)                 | if specified, each sample hist gets added bin-by-bin another sample hist, in each of the regions |
| SubtractSample(s)            | if specified, each sample hist gets subtracted bin-by-bin another sample hist, in each of the regions |
| NormToSample                 | normalize yield of sample to yield of the sample specified by name, normalization happens per region |
| Smooth                       | if set to TRUE, the nominal histograms are smoothed (based on TH1::Smooth but taking into account the original stat uncertainty) |
| AsimovReplacementFor         | only for GHOST and EFT samples; if set, the creation of custom Asimov data-set(s) is triggered; It is possible to create multiple different Asimovreplacements from this one file the syntax via setting multiple asimovs seperated by a comma. Use as: 'AsimovReplacementFor: "dataset1=sample1","dataset2=sample1","dataset3=sample1"' , where "dataset" is the name of a custom Asimov dataset one wants to create (the same name will have to be set under Job->CustomAsimov in order to use it) and "sample" is the sample this GHOST sample will supersede. |
| SeparateGammas               | if set to TRUE, the sample will not contribute to the overall gamma factors for MC stat, but a separate set of them will be added for this sample (through the SHAPE systematic technology); NB: you need to re-run the `n` or `h` step if you want to decorrelate the gammas on existing inputs (`wf` is not enough). If `MCstatThreshold` is set to `NONE`, this option is ignored |
| CorrelateGammasInRegions     | to be used only together with SeparateGammas; can be used to correlate MC stat across regions; example: "SR1:SR2,CR1:CR2:CR3" will use the same NP for the MC stat in each bin of SR1 and SR2 and in each bin of CR1, CR2 and CR3 |
| CorrelateGammasWithSample    | to be used only together with SeparateGammas; can be used to correlate MC stat of this sample with those of another sample (example usecase: when one sample is derived from another one through reweighting, and they are both used in the fit) |
| Morphing                     | add this to each template you have, to do a template fit / morphing; syntax is `<name-of-parameter>,<value-corresponding-to-this-template>`; the POI should be set to `<name-of-parameter>` |
| MCstatScale                  | scales up/down the MC stat size; useful to project sensitivity to larger MC samples |
| SystFromSample               | set it to TRUE (default FALSE) to have this sample inheriting all the systematics from another sample |
| UseGaussianShapeSysConstraint| set it to TRUE (default FALSE) will use Gaussian constraint term for the SHAPE systematics for this sample, e.g. when SeparateGammas: TRUE is used  |
| NoPruning                    | set it to TRUE (default FALSE) will not apply pruning for the sample  |
| GridDID                      | Rucio DIDs for ServiceX to deliver minimal ROOT ntuples from grid; More information is found in the [ServiceX for TRExFitter](interfacing_tools/servicex.md). |
| Template                     | Tell the code that this is a template used for template morphing. Syntax 1D: `target@parameterName:value` (example: `Signal_1p5_172p5@topMass:172.5`), syntax 2D: `target@parameterName1:value1,parameterName2:value2` (example: `Signal_1p5_172p5@topMass:172.5,topWidth:1.32`). Only one SIGNAL sample per target can have this, other samples have to be of type GHOST |
| BootstrapReplicasPlaceholderReplacement | Only for `BOOTSTRAPDATA` samples. Requires three arguments, the first one is the string that will replace the `BOOTSTRAPPLACEHOLDER` place folder. The other two arguments are integers that provide the range for the replicas. See [Bootstrapped data](inference/bootstrapped_data.md) for more information |


### `NormFactor` block settings
| **Option** | **Function** |
| ---------- | ------------ |
| Samples                      | comma-separated list of samples on which to apply the norm factor, or `NONE` to not apply it to any (useful when using expressions of normalization factors) |
| Regions                      | comma-separated list of regions where to apply the norm factor |
| Exclude                      | comma-separated list of samples/regions to exclude |
| Title                        | title of the norm factor |
| Nominal                      | nominal value |
| Min                          | min value |
| Max                          | max value |
| Constant                     | set to TRUE to have a fixed norm factor |
| Category                     | major category to which the NormFactor belongs (instrumental, theory, ttbar, ...) |
| SubCategory                  | minor category for the NormFactor, used to evaluate impact on POI per SubCategory in "i" step, defaults to "NormFactors", do not use "Gammas", "FullSyst", or "combine" as SubCategory names (reserved for special functionality) |
| Expression                   | a way to correlate this norm factor with other norm factors (using AddPreprocessFunction); two arguments, in the form `<expression>:<dependencies>`, where `<dependencies>` should contain the names of the norm factors the expression depends on, their nominal values and existence ranges [example: `(1.+Pmag*cos(theta))/2.:Pmag[0.9,0,1],theta[0,0,3.14]`]; in case the dependencies correspond to exisisting NormFactors, the nominal, min and max values will be in any case taken from the existing NormFactors; in this case, it is possible to avoid specifying the range(s) [example: `(1.+Pmag*cos(theta))/2.:Pmag,theta`] but in this case, it needs to be done for all the parameters in the expression |
| Tau                          | If set, a constraint term will be added to the likelihood for this NF, in the same way as for the Tikhonov regularization (used in unfolding); the constraint will be of the form exp(-(1/2) * tau^2 * (NF-µ)^2), where µ is the Nominal value for the NF, so the larger is tau, the stronger the constraint |
| CorrelateUnfolding           | Only for Unfolding fit. If a name of the Unfolding objects is provided. It will correlate (replace) this NF for a total cross-section for the selection object. Can be used e.g. for signal events in a CR. |


### `ShapeFactor` block settings
| **Option** | **Function** |
| ---------- | ------------ |
| Samples                      | comma-separated list of samples on which to apply the shape factor |
| Regions                      | comma-separated list of regions where to apply the shape factor |
| Title                        | title of the shape factor |
| Nominal                      | nominal value (for all bins) |
| Min                          | min value (for all bins)|
| Max                          | max value (for all bins)|
| Constant                     | set to TRUE to have a fixed shape factor |
| Category                     | major category to which the ShapeFactor belongs (instrumental, theory, ttbar, ...) |
| Expression                   | Allows to reparametrise the ShapeFactors. Syntax: "formula:dependencies" like for NormFactor, separated with `@`. The order has to match the order of bins in the region. Example for a region with 3 bins: `(1+2X+Y):X[1,0,2],Y[1,0,2]@(1+X+4Y):X[1,0,2],Y[1,0,2]@(1+X+Y):X[1,0,2],Y[1,0,2]`. The new parameters are automatically added to the NormFactors and POIs. Exactly one Sample and one Region has to be provided for this ShapeFactor. |

### `Systematic` block settings
| **Option** | **Function** |
| ---------- | ------------ |
| Samples                      | comma-separated list of samples on which to apply the systematic |
| Regions                      | comma-separated list of regions where to apply the systematic |
| Exclude                      | comma-separated list of samples/regions to exclude |
| ExcludeRegionSample          | comma-separated list of region:sample to exclude |
| Type                         | can be HISTO, OVERALL, SHAPE (this refers to the HistFactory Shape Systematic, i.e. uncorrelated bin-by-bin) or STAT (this refers to auto-creation of one systematic from stat uncertainty for each bin of corresponding region - DEPRECATED) |
| Title                        | title of the systematic (will be shown in plots) |
| StoredName                   | if specified, will be used to read and write histograms in the root files under Histograms/ instead of the syst name; useful to decorrelate without re-creating histograms |
| NuisanceParameter            | if specified, this will be given to RooStats instead of the syst name; useful (and recommended) way to correlate systematics |
| IsFreeParameter              | if set to TRUE, the associated constraint term is uniform instead of Gaussian (use with caution), requires workspace re-creation (via `w`), NOTE: this currently does NOT work correctly with shape variations (HistoSys modifiers), see [bug report](https://github.com/root-project/root/issues/9070) |
| IsCorrelated                 | if set to TRUE, the systematic is considered correlated to nominal, currently only has effect on the BootstrapSample option. TRUE by default. |
| Category                     | major category to which the systematic belongs (instrumental, theory, ttbar, ...): used to split pulls plot for same category |
| SubCategory                  | minor category for the systematic, used to evaluate impact on POI per SubCategory in "i" step, defaults to Category setting if it is used, otherwise defaults to "Uncategorised", do not use "Gammas", "FullSyst", or "combine" as SubCategory names (reserved for special functionality) |
| CombineName                  | A unique string for each systematic that you want to combine into a single systematic (e.g.) envelope. This needs to be set for every systematic that needs to be combined. The code will then combine all systematic and modify the _first one_ and then set all other systematics manually to zero. This is executed during the `b` step. |
| CombineType                  | Can be `ENVELOPE`, `STANDARDDEVIATION` (divide by `N-1`), `STANDARDDEVIATIONNODDOF` (no delta degree of freedom, i.e. divide by `N`), `HESSIAN` (divide by `1`) or SUMINSQUARES. Tells the code how to combine the systematics with the same `CombineName`. `STANDARDDEVIATION`, `STANDARDDEVIATIONNODDOF`, and `HESSIAN` do OneSided symmetrisation while for `ENVELOPE` it is recommended to use the symmetrisation for the individual components. SUMINQUARES option will sum systematic uncertainties in squares (bin-by-bin) |
| HistoPathUp                  | only for option HIST, for HISTO or SHAPE systematic: histogram file path for systematic up variation |
| HistoPathDown                | only for option HIST, for HISTO or SHAPE systematic: histogram file path for systematic down variation |
| HistoPathSufUp               | only for option HIST, for HISTO or SHAPE systematic: suffix of the histogram file names for systematic up variation |
| HistoPathSufDown             | only for option HIST, for HISTO or SHAPE systematic: suffix of the histogram file names for systematic down variation |
| HistoFile(s)Up               | only for option HIST, for HISTO or SHAPE systematic: histogram file name(s) for systematic up variation |
| HistoFile(s)Down             | only for option HIST, for HISTO or SHAPE systematic: histogram file name(s) for systematic down variation |
| HistoFileSufUp               | only for option HIST, for HISTO or SHAPE systematic: suffix of the histogram file names for systematic up variation |
| HistoFileSufDown             | only for option HIST, for HISTO or SHAPE systematic: suffix of the histogram file names for systematic down variation |
| HistoNameUp                  | only for option HIST, for HISTO or SHAPE systematic: histogram name for systematic up variation |
| HistoNameDown                | only for option HIST, for HISTO or SHAPE systematic: histogram name for systematic down variation |
| HistoFolderNameUp            | only for option HIST, for HISTO or SHAPE systematic: Name of the folder inside the ROOT file used for the systematic. Example: if your nominal histogram is in "nominal/histo" and the variation is in "sysUp/histo", you can set HistoFolderNameUp to "systUp". Will only replace the first folder in case of nested folders. |
| HistoFolderNameDown          | only for option HIST, for HISTO or SHAPE systematic: Name of the folder inside the ROOT file used for the systematic. Example: if your nominal histogram is in "nominal/histo" and the variation is in "sysDown/histo", you can set HistoFolderNameDown to "systDown". Will only replace the first folder in case of nested folders. |
| HistoFolderHistoFolderSubtractNameUp | only for option HIST, for HISTO or SHAPE systematic: Name of the folder inside the ROOT file used for the systematic to be subtracted e.g. for the JER uncertainty. Example: if your nominal histogram is in "nominal/histo" and the variation is in "sysUp/histo", you can set HistoFolderNameUp to "systUp". Will only replace the first folder in case of nested folders. |
| HistoFolderHistoFolderSubtractNameDown | only for option HIST, for HISTO or SHAPE systematic: Name of the folder inside the ROOT file used for the systematic to be subtracted e.g. for the JER uncertainty. Example: if your nominal histogram is in "nominal/histo" and the variation is in "sysUp/histo", you can set HistoFolderNameUp to "systUp". Will only replace the first folder in case of nested folders. |
| HistoNameSufUp               | only for option HIST, for HISTO or SHAPE systematic: suffix of the histogram names for systematic up variation |
| HistoNameSufDown             | only for option HIST, for HISTO or SHAPE systematic: suffix of the histogram names for systematic down variation |
| HistoPathsDownSubtractSample | only for option HIST, paths for the down variation that will be used for subtraction, e.g. needed for full JER scheme with pseudodata. See `NtuplePathsUpSubtractSample`. |
| HistoPathUpSubtractSample    | only for option HIST, path for the up variation that will be used for subtraction, e.g. needed for full JER scheme with pseudodata. See `NtuplePathsUpSubtractSample`.|
| HistoPathDownSubtractSample  | only for option HIST, path for the down variation that will be used for subtraction, e.g. needed for full JER scheme with pseudodata. See `NtuplePathsUpSubtractSample`.|
| HistoFilesUpSubtractSample   | only for option HIST, files for the up variation that will be used for subtraction, e.g. needed for full JER scheme with pseudodata. See `NtuplePathsUpSubtractSample`.|
| HistoFilesDownSubtractSample | only for option HIST, files for the down variation that will be used for subtraction, e.g. needed for full JER scheme with pseudodata. See `NtuplePathsUpSubtractSample`.|
| HistoFileUpSubtractSample    | only for option HIST, file for the up variation that will be used for subtraction, e.g. needed for full JER scheme with pseudodata. See `NtuplePathsUpSubtractSample`.|
| HistoFileDownSubtractSample  | only for option HIST, file for the down variation that will be used for subtraction, e.g. needed for full JER scheme with pseudodata. See `NtuplePathsUpSubtractSample`.|
| HistoNamesUpSubtractSample   | only for option HIST, names for the up variation that will be used for subtraction, e.g. needed for full JER scheme with pseudodata. See `NtuplePathsUpSubtractSample`.|
| HistoNamesDownSubtractSample | only for option HIST, names for the down variation that will be used for subtraction, e.g. needed for full JER scheme with pseudodata. See `NtuplePathsUpSubtractSample`.|
| HistoNameUpSubtractSample    | only for option HIST, name for the up variation that will be used for subtraction, e.g. needed for full JER scheme with pseudodata. See `NtuplePathsUpSubtractSample`.|
| HistoNameDownSubtractSample  | only for option HIST, name for the down variation that will be used for subtraction, e.g. needed for full JER scheme with pseudodata. See `NtuplePathsUpSubtractSample`.|
| HistoNameSufUpSubtractSample    | only for option HIST, suffix of the up variation that will be used for subtraction, e.g. needed for full JER scheme with pseudodata. See `NtuplePathsUpSubtractSample`.|
| HistoNameSufDownSubtractSample  | only for option HIST, suffix of the down variation that will be used for subtraction, e.g. needed for full JER scheme with pseudodata. See `NtuplePathsUpSubtractSample`.|
| SampleUp                     | if set, the syst variation will be built comparing the sample with another sample after all corrections are done; NB: can be used only if the syst affects one sample only |
| NtuplePath(s)Up              | only for option NTUP, for HISTO or SHAPE systematic: ntuple file path(s) for systematic up variation. UNIX-style globbing supported on UNIX-systems (not Windows)|
| NtuplePath(s)Down            | only for option NTUP, for HISTO or SHAPE systematic: ntuple file path(s) for systematic down variation. UNIX-style globbing supported on UNIX-systems (not Windows) |
| NtuplePathSufUp              | only for option NTUP, for HISTO or SHAPE systematic: suffix of the ntuple file paths for systematic up variation |
| NtuplePathSufDown            | only for option NTUP, for HISTO or SHAPE systematic: suffix of the ntuple file paths for systematic down variation |
| NtupleFile(s)Up              | only for option NTUP, for HISTO or SHAPE systematic: ntuple file name(s) for systematic up variation. UNIX-style globbing supported on UNIX-systems (not Windows) |
| NtupleFile(s)Down            | only for option NTUP, for HISTO or SHAPE systematic: ntuple file name(s) for systematic down variation. UNIX-style globbing supported on UNIX-systems (not Windows) |
| NtupleFileSufUp              | only for option NTUP, for HISTO or SHAPE systematic: suffix of the ntuple file names for systematic up variation |
| NtupleFileSufDown            | only for option NTUP, for HISTO or SHAPE systematic: suffix of the ntuple file names for systematic down variation |
| NtupleName(s)Up              | only for option NTUP, for HISTO or SHAPE systematic: ntuple name(s) for systematic up variation |
| NtupleName(s)Down            | only for option NTUP, for HISTO or SHAPE systematic: ntuple name(s) for systematic down variation |
| NtupleNameSufUp              | only for option NTUP, for HISTO or SHAPE systematic: suffix of the ntuple names for systematic up variation |
| NtupleNameSufDown            | only for option NTUP, for HISTO or SHAPE systematic: suffix of the ntuple names for systematic down variation |
| NtuplePathsUpSubtractSample  | only for option NTUP, paths for the up variation that will be used for subtraction, e.g. needed for full JER scheme with pseudodata. E.g. the systemativ variation can be the MC shifted JER and this option will be used to add the pseudodata variation of JER. Then, the nominal distribution will be added to the difference and considered further in the fit. |
| NtuplePathsDownSubtractSample| only for option NTUP, paths for the down variation that will be used for subtraction, e.g. needed for full JER scheme with pseudodata. See `NtuplePathsUpSubtractSample`. |
| NtuplePathUpSubtractSample   | only for option NTUP, path for the up variation that will be used for subtraction, e.g. needed for full JER scheme with pseudodata. See `NtuplePathsUpSubtractSample`.|
| NtuplePathDownSubtractSample | only for option NTUP, path for the down variation that will be used for subtraction, e.g. needed for full JER scheme with pseudodata. See `NtuplePathsUpSubtractSample`.|
| NtupleFilesUpSubtractSample  | only for option NTUP, files for the up variation that will be used for subtraction, e.g. needed for full JER scheme with pseudodata. See `NtuplePathsUpSubtractSample`.|
| NtupleFilesDownSubtractSample| only for option NTUP, files for the down variation that will be used for subtraction, e.g. needed for full JER scheme with pseudodata. See `NtuplePathsUpSubtractSample`.|
| NtupleFileUpSubtractSample   | only for option NTUP, file for the up variation that will be used for subtraction, e.g. needed for full JER scheme with pseudodata. See `NtuplePathsUpSubtractSample`.|
| NtupleFileDownSubtractSample | only for option NTUP, file for the down variation that will be used for subtraction, e.g. needed for full JER scheme with pseudodata. See `NtuplePathsUpSubtractSample`.|
| NtupleFileSufUpSubtractSample   | only for option NTUP, suffix of the up variation that will be used for subtraction, e.g. needed for full JER scheme with pseudodata. See `NtuplePathsUpSubtractSample`.|
| NtupleFileSufDownSubtractSample | only for option NTUP, suffix of the down variation that will be used for subtraction, e.g. needed for full JER scheme with pseudodata. See `NtuplePathsUpSubtractSample`.|
| NtupleNamesUpSubtractSample  | only for option NTUP, names for the up variation that will be used for subtraction, e.g. needed for full JER scheme with pseudodata. See `NtuplePathsUpSubtractSample`.|
| NtupleNamesDownSubtractSample| only for option NTUP, names for the down variation that will be used for subtraction, e.g. needed for full JER scheme with pseudodata. See `NtuplePathsUpSubtractSample`.|
| NtupleNameUpSubtractSample   | only for option NTUP, name for the up variation that will be used for subtraction, e.g. needed for full JER scheme with pseudodata. See `NtuplePathsUpSubtractSample`.|
| NtupleNameDownSubtractSample | only for option NTUP, name for the down variation that will be used for subtraction, e.g. needed for full JER scheme with pseudodata. See `NtuplePathsUpSubtractSample`. |
| NtupleNameSufUpSubtractSample   | only for option NTUP, suffix of the up variation that will be used for subtraction, e.g. needed for full JER scheme with pseudodata. See `NtuplePathsUpSubtractSample`.|
| NtupleNameSufDownSubtractSample | only for option NTUP, suffix of the down variation that will be used for subtraction, e.g. needed for full JER scheme with pseudodata. See `NtuplePathsUpSubtractSample`. |
| FriendPath(s)Up               | only for option NTUP. |
| FriendPath(s)Down             | only for option NTUP. |
| FriendPath(s)UpSubtractSample | only for option NTUP. |
| FriendPath(s)DownSubtractSample | only for option NTUP. |
| SampleUp                     | if set, the syst variation will be built comparing the sample with another sample after all corrections are done; NB: can be used only if the syst affects one sample only |
| SampleDown                   | if set, the syst variation will be built comparing the sample with another sample after all corrections are done; NB: can be used only if the syst affects one sample only |
| WeightUp                     | only for option NTUP, for HISTO or SHAPE systematic: weight for systematic up variation; it will be multiplied with the `MCweight` defined in the Job and Region blocks, however it will not be multiplied with the `MCweight` defined in the sample block of the reference sample (for this, use `WeightSufUp` instead) |
| WeightDown                   | only for option NTUP, for HISTO or SHAPE systematic: weight for systematic down variation; it will be multiplied with the `MCweight` defined in the Job and Region blocks, however it will not be multiplied with the `MCweight` defined in the sample block of the reference sample (for this, use `WeightSufDown` instead) |
| WeightSufUp                  | only for option NTUP, for HISTO or SHAPE systematic: additional weight for systematic up variation (also multiplied with the `MCweight` acting on the nominal sample) |
| WeightSufDown                | only for option NTUP, for HISTO or SHAPE systematic: additional weight for systematic down variation (also multiplied with the `MCweight` acting on the nominal sample) |
| IgnoreWeight                 | if set to `TRUE`, weights from Job, Region and Sample will be ignored. If set to a string, that particular substring will be ignored from the weight string |
| Symmetrisation               | can be ONESIDED, TWOSIDED, ABSMEAN and MAXIMUM (...); for no symmetrisation, skip the line; ONESIDED = only one variation provided (e.g. up variation), down variation will be added as mirrored version, TWOSIDED = (up-down)/2 variation is calculated bin-by-bin, this is used as up variation and then mirrored to down variation, ABSMEAN = ((abs(up)+abs(down))/2) can be used when both variations have the same sign, MAXIMUM = take variations with larger abs value w.r.t nominal and take this in each bin, this might flip signs!, MAXIMUMKEEPSIGN = looks at the up variation, if it is larger than down, no change is made, if down variation is larger, the up variation is modified to be nom - down, the down varaition is then mirrored (this preserves the sign of the up variation, just modifies the size). PLEASE BE VERY CAREFUL WHEN USING THESE SYMMETRISATION OPTIONS AS THEY MIGHT MODIFY THE HISTOGRAM IN AN UNEXPECTED WAY. ALWAYS CHECK THE PLOTS IN THE SYSTEMATICS FOLDER |
| Smoothing                    | smoothing code to apply; use 40 for default smoothing; for no smoothing, skip the line |
| OverallUp                    | for OVERALL systematic: the relative "up" shift (0.1 means +10%) |
| OverallDown                  | for OVERALL systematic: the relative "down" shift (-0.1 means -10%) |
| ScaleUp                      | for OVERALL, HISTO or SHAPE systematic: scale difference between "up" and nominal by a factor, or different factors for different regions (with the syntax `region1:1.2,region2:0.9`) |
| ScaleDown                    | for OVERALL, HISTO or SHAPE systematic: scale difference between "down" and nominal by a factor, or different factors for different regions (with the syntax `region1:1.2,region2:0.9`) |
| ReferenceSample              | if this is specified, the syst variation is evaluated w.r.t. this reference sample (often a GHOST sample) instead of the nominal, and then the relative difference is propagated to nominal.|
| ReferenceSmoothing           | if this is specified, the syst variation is smoothed wrt a specified sample (Must appear in `Samples` for this syst) and then the smoothed variations are copied bin by bi to all other samples specified. Useful when `Morphing` is used |
| ReferencePruning             | if this is specified, the syst variation is pruned wrt a specified sample (Must appear in `Samples` for this syst) and then the same pruning is applied to all specified samples |
| DropShapeIn                  | specify regions or samples where you want the smoothing / pruning to be forced to drop the shape and keep only norm. When `all` is used, the shape is dropped for all regions and all samples |
| DropNorm                     | the same as the previous one, but to drop the norm and keep only the shape |
| DropNormSpecial              | Only effective when `CombineName` is used to combine special systematics. A list of region names can be specified to drop the normalisation for the combined systematic in those regions. This option has to be used for at least one of the systematics that are being combined |
| KeepNormForSamples           | list of samples (or sum of samples, in the form smp1+smp2), comma separated, for which the systematic gets shape only in each region |
| DummyForSamples              | list of samples, comma separated, for which the systematic gets created as a dummy one (syst variation = nominal); useful when used in combination with KeepNormForSamples |
| NoPruning                    | Force the code to skip pruning for the systematic |
| PreSmoothing                 | if set to TRUE, a TH1::Smooth-based smoothing is applied, prior to the usual smoothing (if set) |
| SmoothingOption              | if not set smoothing option from Job option is taken. Choose which smoothing option to use for this systematic (this will overwrite the general smoothing option for this), allowed parameters are: MAXVARIATION (default), TTBARRESONANCE (see also [FAQ section](faq.md)), COMMONTOOLSMOOTHMONOTONIC, COMMONTOOLSMOOTHPARABOLIC, KERNELRATIOUNIFORM, KERNELDELTAGAUSS or KERNELRATIOGAUSS. |
| Decorrelate                  | decorrelate systematic, can take values REGION (decorrelate across regions), SAMPLE (decorrelate across samples), SHAPEACC (decorrelate shape and acceptance effects); can be used to change behaviour of a systematic without having to re-run the n or b step |
| ForceShape                   | Can be: `NOSHAPE` (default) - no changes to the uncertainty, `LINEAR` will create a linear shape from left up variation to bottom down variation ased on the original up and down variations or `TRIANGULAR` that will create a triangular shape that is increasing until the middle of the distribution and then decreasing back to 0. The other variation is symmetrised. |

### `Morphing` block settings
| **Option** | **Function** |
| ---------- | ------------ |
| FitFunction                      | Can be `LINEAR`, `QUADRATIC`, `CUBIC` or `QUARTIC`, tells the code what fit function is used in each bin |
| ParamStartValue                  | Allows to "help" the fit to converge by setting the starting values of the parameters. Syntax: `target@egionName@binIndex(from 0):parameterIndex:value`, comma separated (example: `signalSample@Region1@0:0:1.4,Region1@0:1:2,Region2@0:1:2`). The formulae are defined as follows: 1D linear: `[0]*x + [1]`, 1D quadratic: `[0]*x*x + [1]*x + [2]`, 2D linear: `[0] * x + [1] * y + [2]`, 2D quadratic: `[0]*x*x + [1]*y*y + [2]*x*y + [3]*x + [4]*y + [5]` |
| ParamLimits                     | Allows to "help" the fit to converge by setting the limits of the parameters. Syntax: `target@regionName@binIndex(from 0):parameterIndex:min:max`, comma separated (example: `signalSample@Region1@0:0:0:2,Region1@0:1:0:2,Region2@0:1:0:2`). The formulae are defined as follows: 1D linear: `[0]*x + [1]`, 1D quadratic: `[0]*x*x + [1]*x + [2]`, 2D linear: `[0] * x + [1] * y + [2]`, 2D quadratic: `[0]*x*x + [1]*y*y + [2]*x*y + [3]*x + [4]*y + [5]` |
| ParamRangeScale                 | Sets the limits of the parameters used in the formulae for the TRExFitter fit. The range is set to `value` times max template - min template. `value` can be set with this option, default is 0.5 |
| Chi2WarningLimit                | Sets the limit for printing warnings from the individual bin fits if chi^2/NDF is larger than this value. Default is 1.5 |
| Make1DProjections | If set to `TRUE`, 1D projections of 2D parametrisation are plotted and compared to template yields in subfolder `Templates`. Default is `FALSE`. |

## Multi-fit
These options are for multi-fits, performed with action `m`.

### Multi-fit `Job` block settings
| **Option** | **Function** |
| ---------- | ------------ |
| Label                        | the label which will be shown on plots |
| OutputDir                    | the name of the output directory |
| LumiLabel                    | the luminosity label that will be shown on the plots |
| CmeLabel                     | the center of mass energy label that will be shown on the plots |
| CombiLabel                   | the name of the combination that will be shown on the plots, default is "Combined" |
| SaveSuf                      | added to file name of histograms, for usage with hupdate (equivalent to command line option) |
| ShowObserved                 | can be TRUE or FALSE, flag to turn on/off the observed values on the plots |
| LimitTitle                   | the title for limit that will be shown on the plots |
| POITitle                     | the title of the POIs, separated by commas, that will be shown on X axis  |
| CompareLimits                | can be TRUE or FALSE, flag to compare to Limit values |
| ComparePOI                   | can be TRUE or FALSE, flag to compare to POI values |
| ComparePulls                 | can be TRUE or FALSE, flag to compare to pulls values |
| PlotCombCorrMatrix           | can be set to TRUE or FALSE, flag to build correlation matrix from the combined systematics |
| CorrelationThreshold         | Threshold used to draw the correlation matrix (only systematics with at least one correlation larger than than draw) (0.05:5%) |
| UseGammasForCorr             | If set to `TRUE` will add gammas into correlation matrix plot. Default is `FALSE` |
| Combine                      | can be TRUE or FALSE, set to TRUE if you want to perform actual combination (followed by `mwf`) |
| Compare                      | can be TRUE or FALSE, set to TRUE if you want to compare values |
| StatOnly                     | can be TRUE or FALSE, set to TRUE if the fits are stat only fits |
| IncludeStatOnly              | can be TRUE or FALSE, set to TRUE if you want to include stat only fits |
| POIName                      | the name of the POI in the configs |
| POIRange                     | the range of the chosen POIs, in the for of `min1:max1,min2:max2`, where the number of options needs to match the number fo POIs |
| LimitMax                     | set maximum value for the limit |
| POIPrecision                 | comma separated strings, set precision of the POIs |
| DataName                     | can be "obsData", "asimovData", or custom string, if nothing is specified the observed data will be used |
| FitType                      | can be SPLUSB or BONLY |
| NPCategories                 | comma separated list of NP categories |
| SetRandomInitialNPval        | provide a float  |
| SetRandomInitialNPvalSeed    | provide an int |
| NumCPU                       | a number of CPU cores used for the fit |
| FastFit                      | can be TRUE or FALSE |
| FastFitForRanking            | can be TRUE or FALSE |
| NuisParListFile              | Name of file containing list of nuisance parameters, with one parameter per line, and names just like in the `Fits/*txt` file. The order will be used for the plots created with `ComparePulls`. |
| PlotSoverB                   | if set to TRUE will plot signal over background plots |
| SignalTitle                  | a title of the signal for the plots |
| FitResultsFile               | a name of the txt file with fit results |
| LimitsFile                   | a name of the file with limits results |
| BonlySuffix                  | a suffix of the background only fits |
| ShowSystForPOI               | can be TRUE or FALSE, set to TRUE if you want to show systematics for POI |
| doLHscan                     | comma separated list of NP(or POIs) to run LH scan, if first parameter is "all" it will be run for all NP |
| do2DLHscan                   | produces 2D likelihood scan between the chosen parameters. Syntax: "paramX1,paramY1:param X2,paramY2". Warning takes long time. You can reduce the number of steps via `LHscanSteps`. Alternatively you can split up the 2D scan in slices with `Parallel2Dscan` |
| LHscanMin                    | minimum value for the LH scan on x-axis (default is Norm min). This also effect the x-axis in a 2D scan |
| LHscanMax                    | maximum value for the LH scan on x-axis (default is Norm max). This also effect the x-axis in a 2D scan |
| LHscanSteps                  | number of steps on the LH scan (default is 30) . This also effect the x-axis in a 2D scan ||
| LHscanMinY                   | minimum value for the 2D-LH scan on y-axis (default it Norm min) |
| LHscanMaxY                   | maximum value for the 2D-LH scan on y-axis (default is Norm max) |
| LHscanStepsY                 | number of steps on the LH scan in y-direction (default is 30, but if not specified it uses LHscanSteps) |
| PlotOptions                  | same as for "standard" fits |
| Logo                         | can be TRUE or FALSE, use TRUE to show `TRExFitter` logo |
| DebugLevel                   | set level of debug output |
| RunROOTMacros                | can be TRUE or FALSE, set to TRUE to run the common scripts in root interpreter in stead of running the directly compiled version (FALSE, default) |
| POILabel                     | names of the POIs shown on plots (size and order has to match the POIs defined), default is `#\mu` |
| POINominal                   | values of the nominal (SM) prediction for POIs (size and order has to match the POIs defined), default is `1` |
| ShowTotalOnly                | If set to TRUE will show only total uncertainty on the POI plots. Default is FALSE |
| POIAsimov                    | Sets the the values of the POIs for the fit (size and order has to match the POIs defined). Needs to be used with `DataName: asimovData`. Default is 1. |
| POIInitial                   | Sets the initial value of the POIs for the fit. Comma separated list of values. The size and order has to match the definition of POIs. |
| HEPDataFormat                | If set to `TRUE` will produce output in HEPData yaml format. |
| UheppFormat                  | If set to `TRUE` will produce plots in Uhepp format. |
| FitStrategy                  | Set Minuit2 fitting strategy, can be: 0, 1, 2 or 3. If negative value is set the default is used (1) |
| BinnedLikelihoodOptimization | Can be set to TRUE or FALSE (default). If se to TRUE, will use the `BinnedLikelihood` optimisation of RooFit that has significant speed improvements, but results in less stable correlation matrix computation |
| UsePOISinRanking             | If set to `TRUE` (default is `FALSE`) will include POIs as NPs in the ranking |
| ShiftGlobalObservablesInRanking | If set to `TRUE` (default is `FALSE`) will run ranking by shifting the global observables instead of shifitng and fixing a nuisance parameter |
| UseHesseBeforeMigrad         | If set to `TRUE` (default is `FALSE`) will run hesse() method before migrad, this can help with convergence in some cases |
| UseNLLwithoutOffsetInLHscan  | If set to `TRUE` (default) will use NLL values that dont use offset subtraction |
| Regions                      | A comma separated list of regions to be considered. If not provided, all regions are used. Does NOT impact the worspace combination (fit). |
| MultiStageFit                | Same setting as in the standalone fit |
| NPCutOff                     | Same setting as in the standalone fit |
| PlotUnfoldedData             | Only valid when `FitType: UNFOLDING` is used. Will produce the unfolded data plot using the MC truth style/inputs from the first config file used. |
| UnfoldingShowStatOnlyError   | If set to `TRUE` (default is `FALSE`), will add stat-only error band on the unfolded plots. *Requires to run IncludeStatOnly: TRUE* to get the stat only results. When Using `IncludeStatOnly: TRUE`, this option defaults to `TRUE`.|
| UnfoldingShowUncertaintyBreakdown   | If set to `TRUE` (default is `FALSE`), when running an UNFOLDING fit,this will produce a histograms visualising the grouped impact. Is produced during `GroupedImpact=combine` step. |
| UnfoldingUncertaintyBreakdownTotal | If set to `TRUE` (default is `TRUE`), will show the total uncertainty when `UnfoldingShowUncertaintyBreakdown` is set. When set to `FALSE` will only show total systematics instead of total (stat+syst) uncertainty. |
| PlotGammas                   | If set to `TRUE` (default is `FALSE`), will produce the gamma plot for the combined fit during the 'mf' step. |
| BlindedParameters            | Blinded parameters. The ones in the individual config files are automatically propagated |
| RankingPOIName               | Custom name for the POI for ranking plots. Comma separated list. The number and order must match the POI setting. Default is `#mu` |
| RankingPOIAxisScale          | Order of magnitude of the scale for the POI axis for ranking plots. Comma separated list. The number and order must match the POI setting. Default is 1.0 |
| RankingUpperAxisNdivision    | Standard ROOT Ndivision option for upper axis for ranking plots. Comma separated list. The number and order must match the POI setting. Default is 510 |
| RankingNPfraction            | Value between 0 and 1, gives the fraction of the NPs to be used for ranking based on the highest correlations with the POIs. This is relevant when running all NPs in one job. |
| UseHesse                     | Can be set to `TRUE` (default) or `FALSE`. Tells the code to use hesse() call in the minimisation during the `f` step |
| MaximumNumberFCNcalls        | Maximum number of function calls during minimisation. If set to negative value (default) 500 x N will be used for N < 100 (RooFit default) and 5 x N^2 for N > 100, where N is the number of the free parameters in the fit. |
| ToleranceScale               | Value to be used to scale the default tolerance (set to 0.01) for the fit minimisation. The default is 1, i.e. the default tolerance is used. |
| UseModularL                  | If set to `TRUE` (default is `FALSE`) the likelihood inimisation will use the RooFit::ModularL option that allows for a true multi-processing for the gradient calculation thus making the minimisation more efficient when using multiple CPUs |
| NLLOffset		      | Set the likelihood offsetting mode. Allowed values are: `INITIAL` (default), which offsets the likelihood by its initial value, `BIN`, which applies a bin-by-bin offset with a template histogram model based on the obersved data, or `NONE`. Refer to `RooFit::RooAbsPdf::createNLL()` documentation for more information. |
| FitToys                      | if set to N > 0, N toys are generated and fitted |
| ToysHistoNbins               | If FitToys is used, set number of bins for toys histogram output |
| ToysSeed                     | Set initial seed for the toys generation. Useful for generation of multiple independent parallel toys jobs, the outputs of which should be combined later by the user. Default is 1234. NOTE: Parallel jobs will each use a range of seeds from (ToySeed)->(ToySeed+NToys). Each job must therefore use a unique seed starting beyond the range of the previous job - otherwise the toys will statistically overlap. |
| FitToysRandomInitialNormFactorValues | Allows to set random initial values for the NormFactors during the toys fitting (in the `f` step). This might be needed for fits with multiple minima, e.g. EFT fit. Syntax: comma separated list of `normFactorName:minimum:maximum`, where `normFactorName` is the name of the NF to be randomised, `minimum` and `maximum` are the values to be used in the random uniform generation for the starting points. E.g. `ctg:-1:1,ctW:-0.5:0.5` |
| FitToysLHscanCondition | Allows to run LH scan for a toy dataset falling into some range of the fitted values during the toys fitting (in the `f` step). Syntax: comma separated list of `normFactorName:minimum:maximum`, where `normFactorName` is the name of the NF to be randomised, `minimum` and `maximum` are the values where the given toys should fall. Will run the LH scan only on the first "hit". E.g. `ctg:-1:1,ctW:-0.5:0.5` |
| ToysLHScanForAll            | If set to `TRUE` (default is `FALSE`), will run LHscan for all POIs for all toys (this can be very slow!). No plots will be produced, but the results will be stored in a ROOT file in the `LHoodPlots/` folder |
| ToysOnlyStatFluctuation     | If set to `TRUE` (default is `FALSE`), when generating the toys, only the statistical fluctuations will be considered and not the systematic ucnertainties. The fit for each toy will use the full model. To run StatOnly toys with StatOnly fits, generate StatOnly workspace and run the toys |


### Multi-fit `Fit` block settings
| **Option** | **Function** |
| ---------- | ------------ |
| Options          | additional options, accepting only float as arguments - useful for adding your functionalities & flags in a quick way, since they need minimal changes in the code) ... |
| Label            | the label of the values from this config that will be shown on the plots |
| LoadSuf          |
| ConfigFile       | the path to the config file that you want to combine/compare |
| Workspace        | the path to the workspace that you want to combine/compare |
| FitResultsFile   | the path to the file with fit results |
| LimitsFile       | the path to the file with limits results |
| POIName          | the names of the POIs |
| Directory        | the path to the directory |
| InputName        | the name of the input |
| UseInFit         | Set to `TRUE` by default, if set to `FALSE` will use the config in comparison plots, but will not be used to create the workspace and will not be used in the fit |
| UseInComparison  | Set to `TRUE` by default, if set to `FALSE` will not use the config in comparison plots. |



### Multi-fit `Limit` block settings
| **Option** | **Function** |
| ---------- | ------------ |
| LimitType                    | can be ASYMPTOTIC (default) or TOYS (TOYS uses WS as in the 'f' step)|
| LimitBlind                   | can be TRUE or FALSE (TRUE means that ALL regions are blinded) |
| SignalInjection              | if set to TRUE, expected signal with signal injection is evaluated |
| SignalInjectionValue         | Value for the injected signal |
| POI                          | Name of the POI to be used in case of multiple POIs
| ParamName                    | Name for the parameter in the output ROOT file |
| ParamValue                   | Value of the parameter in the output file (e.g. 172.5 for top mass) |
| OutputPrefixName             | Prefix for the output ROOT file |
| ConfidenceLevel              | Confidence level for the CLs. Default is 0.95 |
| SplusBToys                   | Only for limit type `TOYS`. Set the number of toys for SplusB |
| BonlyToys                    | Only for limit type `TOYS`. Set the number of toys for Bonly |
| ScanSteps                    | Only for limit type `TOYS`. Number of steps for limit scanning |
| ScanMin                      | Only for limit type `TOYS`. Min for limit scanning |
| ScanMax                      | Only for limit type `TOYS`. Max for limit scanning |
| LimitPlot                    | Only for limit type `TOYS`. If set to `TRUE` (default) will produce brazilian-style plot in the Limits/ folder |
| LimitFile                    | Only for limit type `TOYS`. If set to `TRUE` (default) will produce ROOT file in the Limits/ folder with information per point |
| FitStrategy           | Set Minuit2 Hesse strategy for limit extraction, can be: 0, 1, 2 or 3. The default is 1 (No `Hesse`). Accuracy and computational cost increase with this value. |
| ToysSeed                     | Seed for the random numbers in case of TOYS type |

### Multi-fit `Significance` block settings
| **Option** | **Function** |
| ---------- | ------------ |
| SignificanceType             | can be ASYMPTOTIC (default) or TOYS (TOYS uses WS as in the 'f' step)|
| SignificanceBlind            | can be TRUE or FALSE (TRUE means that ALL regions are blinded) |
| POI                          | Name of the POI to be used in case of multiple POIs
| POIAsimov                    | value of the POI to inject in the Asimov dataset in LimitBlind is set to TRUE |
| ParamName                    | Name for the parameter in the output ROOT file |
| ParamValue                   | Value of the parameter in the output file (e.g. 172.5 for top mass) |
| OutputPrefixName             | Prefix for the output ROOT file |
| SplusBToys                   | Only for significance type `TOYS`. Set the number of toys for SplusB. Default value is 0 as this is not needed for significance, it is only useful for plots for comparison |
| BonlyToys                    | Only for significance type `TOYS`. Set the number of toys for Bonly |
| ToysSeed                     | Seed for the random numbers in case of TOYS type |

### UnfoldingSample block
| **Option** | **Function** |
| ---------- | ------------ |
| Title                        | for plots |
| FillColor                    | for plots |
| LineColor                    | for plots |
| LineWidth                    | for plots |
| ResponseMatrixFile(s)        | same as for Job but per sample |
| ResponseMatrixName(s)        | same as for Job but per sample |
| ResponseMatrixPath(s)        | same as for Job but per sample |
| AcceptanceFile(s)            | same as for Job but per sample |
| AcceptanceName(s)            | same as for Job but per sample |
| AcceptancePath(s)            | same as for Job but per sample |
| SelectionEffFile(s)          | same as for Job but per sample |
| SelectionEffName(s)          | same as for Job but per sample |
| SelectionEffPath(s)          | same as for Job but per sample |
| MigrationEffFile(s)          | same as for Job but per sample |
| MigrationEffName(s)          | same as for Job but per sample |
| MigrationEffPath(s)          | same as for Job but per sample |
| Regions                      | Comma separated list of regions |
| Type                         | Can be `STANDARD` (default) or `GHOST`. `GHOST` should be used only for samples that will then be used as `ReferenceSample` |
| Gammas                       | Can be `SEPARATED` (default) or `DISABLED`. `SEPARATED` will use SeparateGammas for each subsample of signal - effectivelly adding one NP per response matrix bin. `DISABLED` will remove gammas from the signal completely |
| SubSampleRegions             | used to allow samples generated from certain truth bins to populate only a set of regions; example usage: `1:"region1",1:"region2",2:"region3"` (here truth bin 1 will be folded to regions 1 and 2 only, while truth bin 2 will populate only region 3) |
| NoPruning                    | propagated to all subsamples, same as for Sample |

### UnfoldingSystematic block
| **Option** | **Function**               |
| ---------- | ------------               |
| Samples                                 | UnfoldingSamples affected by this uncertainty |
| Regions                                 | Regions affected by this uncertainty |
| NuisanceParameter                       | Used to correlate systematics |
| Type                                    | HISTO/OVERALL/SHAPE/STAT |
| Title                                   | for plots |
| Category                                | same as for Systematic |
| Category                                | same as for Systematic |
| Symmetrisation                          | same as for Systematic |
| SmoothingOption                         | same as for Systematic |
| Smoothing                               | same as for Systematic |
| ResponseMatrixFile(s)Up                 | self-explanatory |
| ResponseMatrixName(s)Up                 | self-explanatory |
| ResponseMatrixFolderNameUp              | self-explanatory |
| ResponseMatrixPath(s)Up                 | self-explanatory |
| ResponseMatrixFile(s)Down               | self-explanatory |
| ResponseMatrixName(s)Down               | self-explanatory |
| ResponseMatrixFolderNameDown            | self-explanatory |
| ResponseMatrixPath(s)Down               | self-explanatory |
| AcceptanceFile(s)Up                     | self-explanatory |
| AcceptanceName(s)Up                     | self-explanatory |
| AcceptanceFolderNameUp                  | self-explanatory |
| AcceptancePath(s)Up                     | self-explanatory |
| AcceptanceFile(s)Down                   | self-explanatory |
| AcceptanceName(s)Down                   | self-explanatory |
| AcceptanceFolderNameDown                | self-explanatory |
| AcceptancePath(s)Down                   | self-explanatory |
| SelectionEffFile(s)Up                   | self-explanatory |
| SelectionEffName(s)Up                   | self-explanatory |
| SelectionEffFolderNameUp                | self-explanatory |
| SelectionEffPath(s)Up                   | self-explanatory |
| SelectionEffFile(s)Down                 | self-explanatory |
| SelectionEffName(s)Down                 | self-explanatory |
| SelectionEffFolderNameDown              | self-explanatory |
| SelectionEffPath(s)Down                 | self-explanatory |
| MigrationFile(s)Up                      | self-explanatory |
| MigrationName(s)Up                      | self-explanatory |
| MigrationFolderNameUp                   | self-explanatory |
| MigrationPath(s)Up                      | self-explanatory |
| MigrationFile(s)Down                    | self-explanatory |
| MigrationName(s)Down                    | self-explanatory |
| MigrationFolderNameDown                 | self-explanatory |
| MigrationPath(s)Down                    | self-explanatory |
| ResponseMatrixPath(s)UpSubtractSample   | For special systematics, e.g. full JER |
| ResponseMatrixPath(s)DownSubtractSample | For special systematics, e.g. full JER |
| ResponseMatrixFile(s)UpSubtractSample   | For special systematics, e.g. full JER |
| ResponseMatrixFile(s)DownSubtractSample | For special systematics, e.g. full JER |
| ResponseMatrixName(s)UpSubtractSample   | For special systematics, e.g. full JER |
| ResponseMatrixName(s)DownSubtractSample | For special systematics, e.g. full JER |
| ResponseMatrixFolderNameUpSubtractSample   | For special systematics, e.g. full JER |
| ResponseMatrixFolderNameDownSubtractSample | For special systematics, e.g. full JER |
| MigrationPath(s)UpSubtractSample        | For special systematics, e.g. full JER |
| MigrationPath(s)DownSubtractSample      | For special systematics, e.g. full JER |
| MigrationFile(s)UpSubtractSample        | For special systematics, e.g. full JER |
| MigrationFile(s)DownSubtractSample      | For special systematics, e.g. full JER |
| MigrationName(s)UpSubtractSample        | For special systematics, e.g. full JER |
| MigrationName(s)DownSubtractSample      | For special systematics, e.g. full JER |
| MigrationFolderNameUpSubtractSample        | For special systematics, e.g. full JER |
| MigrationFolderNameDownSubtractSample      | For special systematics, e.g. full JER |
| AcceptancePath(s)UpSubtractSample       | For special systematics, e.g. full JER |
| AcceptancePath(s)DownSubtractSample     | For special systematics, e.g. full JER |
| AcceptanceFile(s)UpSubtractSample       | For special systematics, e.g. full JER |
| AcceptanceFile(s)DownSubtractSample     | For special systematics, e.g. full JER |
| AcceptanceName(s)UpSubtractSample       | For special systematics, e.g. full JER |
| AcceptanceName(s)DownSubtractSample     | For special systematics, e.g. full JER |
| AcceptanceFolderNameUpSubtractSample       | For special systematics, e.g. full JER |
| AcceptanceFolderNameDownSubtractSample     | For special systematics, e.g. full JER |
| SelectionEffPath(s)UpSubtractSample     | For special systematics, e.g. full JER |
| SelectionEffPath(s)DownSubtractSample   | For special systematics, e.g. full JER |
| SelectionEffFile(s)UpSubtractSample     | For special systematics, e.g. full JER |
| SelectionEffFile(s)DownSubtractSample   | For special systematics, e.g. full JER |
| SelectionEffName(s)UpSubtractSample     | For special systematics, e.g. full JER |
| SelectionEffName(s)DownSubtractSample   | For special systematics, e.g. full JER |
| SelectionEffFolderNameUpSubtractSample     | For special systematics, e.g. full JER |
| SelectionEffFolderNameDownSubtractSample   | For special systematics, e.g. full JER |
| ReferenceSample                         | If a name of one of the UnfoldingSamples is provided, the response matrix for this systematic will be modified by subtracting difference between the reference UnfoldingSample and the nominal one |
| OverallUp                               | for OVERALL type only: the relative "up" shift (0.1 means +10%) |
| OverallDown                             | for OVERALL type only: the relative "down" shift (-0.1 means -10%) |
| CombineName                             | same as the Systematic version |
| CombineType                             | same as the Systematic version |
| DropShapeIn                             | Comma separated list of regions where the shape component from all subsamples is dropped (the effect will be a pure normalisation one) for a given systematic |
| DropNorm                                | Comma separated list of regions where the normalisation component from all subsamples is dropped (the effect will be a pure shape one) for a given systematic |
| ScaleUp                                 | for OVERALL, HISTO or SHAPE systematic: scale difference between "up" and nominal by a factor, or different factors for different regions (with the syntax `region1:1.2,region2:0.9`) |
| ScaleDown                               | for OVERALL, HISTO or SHAPE systematic: scale difference between "down" and nominal by a factor, or different factors for different regions (with the syntax `region1:1.2,region2:0.9`) |

### Unfolding block
| **Option** | **Function** |
| ---------- | ------------ |
| MatrixOrientation            | Can be TRUTHONHORIZONTAL/TRUTHONVERTICAL, self explanatory |
| TruthDistributionPath        | Globally set the path, will be overwritten by TruthSample |
| TruthDistributionFile        | Globally set the path, will be overwritten by TruthSample |
| TruthDistributionName        | Globally set the path, will be overwritten by TruthSample |
| NumberOfTruthBins            | Number of truth bins (can be only one truth distribution but can have more reco distributions - regions) |
| Tau                          | Tikhonov regularization parameter, use as e.g. `1:2,3:1.7`, this will set the parameter to bins 1 and 3, with values 2 and 1.7 respectively; alternatively, a single value can be given, which will be used for all the unfolding norm-factors |
| TitleX                       | Name of the title on unfolded plots |
| TitleY                       | Name of the title on unfolded plots |
| RatioYmax                    | Used for SetRangeUser |
| RatioYmin                    | Used for SetRangeUser |
| LogX                         | Set to TRUE to use logarithmic scale for unfolded plots |
| LogY                         | Set to TRUE to use logarithmic scale for unfolded plots |
| TitleOffsetX                 | scale of the original offset (default is 1) |
| TitleOffsetY                 | scale of the original offset (default is 1) |
| ErrorBandColor               | colour of the total error band in the unfolded plots, default is kGray+1 |
| StatErrorBandColor           | colour of the stat-only error band in the unfolded plots, default is kGray |
| RatioLineStyle               | style of the line in the ratio plot at Y=1, default is 2 |
| RatioLineColor               | colour of the line in the ratio plot at Y=1, default is kRed |
| RatioLineWidth               | width of the line in the ratio plot at Y=1, default is 2. If set to 0 the line will not be added to the plot |
| LegendXposition              | X position of the legend in the unfolded plot, default is 0.5 |
| LegendTextSize               | text size of the legend, default uses trex style default |
| ScaleRangeY                  | scale of the Y axis for the upper panel of the result plot (will use this value times the maximum). If set to negative value, wil use default (`1.5` for linear scale, `1e6` for log scale)  |
| UnfoldingResultMin           | Minimum for the normalisation factors for bins (Default is 0) |
| UnfoldingResultMax           | Maximum for the normalisation factors for bins (Default is 2) |
| NominalTruthSample           | Name of the TruthSample that should be used as nominal for folding. Has to be set! |
| MigrationTitleX              | name of the title on migration/response matrix plots |
| MigrationTitleY              | name of the title on migration/response matrix plots |
| MigrationLogX                | for migration/response plots |
| MigrationLogY                | for migration/response plots |
| MigrationTitleOffsetX        | for migration/response plots |
| MigrationTitleOffsetY        | for migration/response plots |
| MigrationZmin                | for migration plots |
| MigrationZmax                | for migration plots |
| ResponseZmax                 | for response plots |
| ResponseZmin                 | for response plots |
| PlotSystematicMigrations     | if set to TRUE will plot migration/response plots for all systematics |
| MigrationText                | if set to TRUE will show numbers in migration/response matrix plots |
| DivideByBinWidth             | if set to TRUE will divide the bin content by bin width in the final plot with unfolded data |
| DivideByLumi                 | if set to a value > 0 will divide the bin content by the provided value (default: set to -1, disabled) |
| UnfoldNormXSec               | if set to TRUE the result will be in the form of normalized cross-section, or relative cross-section, sigma(bin-1)/sigma(tot): the total cross-section is fitted as nuisance parameter, and the relative cross-section in one of the bins (selectable with the option `UnfoldNormXSecBinN`) is obtained as 1 - the other relative cross-sections (error is propagated) |
| UnfoldNormXSecBinN           | in case `UnfoldNormXSec` is set to TRUE, one can specify which bin to obtain as a function of the cross-sections in the other bins (if not set, the last bin of the truth distribution will be selected) |
| AlternativeAsimovTruthSample | Can be used to create Asimov dataset by folding alternative (non-nominal) truth sample that is provided to get the reco distribution for the signal. |
| Expressions                  | a way to correlate the unfolding norm factors with other norm factors (other unfolding ones or not); analogous to the NormFactor option Expression, but accepts a list of expressions, with this format `<norm-factor-1>=<expression>:<dependencies>,<norm-factor-2>=<expression>:<dependencies>` [example: `"Unfolding_Bin_002_mu"="0.5*(Unfolding_Bin_001_mu+Unfolding_Bin_003_mu)":"Unfolding_Bin_001_mu[-100,100],Unfolding_Bin_003_mu[-100,100]","Unfolding_Bin_005_mu"="Unfolding_Bin_004_mu":Unfolding_Bin_004_mu[-100,100]`] (NB: mandatory usage of quotation marks in case of expressions with more that one argument, as in the example). If you want to use some parameters of the truth histogram, e.g. the truth bin yield of bin 2, you can add the following string to the expression: `@Yield2` - this will be replaced on the fly with the value from the histogram. The supported replacement strings are: `@YieldX` (BinContent), `@WidthX` (BinWidth), `@EdgeX` (BinLowEdge), `@CenterX` (GetBinCenter) and `@Integral` (Integral of the histogram). The `X` value has to be an integer index of the bin, starting from 1. Example: `Expressions: "Unfolding_Bin_001_mu"="@Yield1*Unfolding_Bin_002_mu:Unfolding_Bin_002_mu[1,-10,10]` |
| UnfoldingChi2Type            | can be set to `EMPTY` (default), will not show chi^2 values for unfolded data and MC in the unfolding plot. If set to `CHI2`, will show the chi^2 values, `CHI2/NDF` will show chi^2/NDF values and `PROB` will show the probability. In all cases, all three values are printed in the terminal |

### TruthSample block
| **Option** | **Function** |
| ---------- | ------------ |
| Title                         | for plots |
| LineColor                     | for plots |
| LineStyle                     | for plots |
| TruthDistributionPath         | folder path for truth distributions |
| TruthDistributionFile         | file path for truth distributions |
| TruthDistributionName         | name of the histogram in the file for truth distributions |
| UseForPlotting                | Can be set to `TRUE` (default) of `FALSE`, tells the code if the given truth distribution will appear on the final plot with unfolded data |
|  UnfoldingName                | String representing the Unfolding block. This is needed in case of multiple Unfolding blocks to associate the TruthSample to the Unfolding block |
