# Uncertainty breakdown using the covariance matrix

Several procedures to obtain uncertainty breakdowns from the total uncertainty are available and commonly used in profile-likelihood fits. The "ranking" procedure and "grouped impact" procedure commonly used are described [here](ranking.md) and [here](grouped_impact.md), respectively.
An alternative approach using the covariance matrix obtained from the fit is available.
The approach is described in this [paper](https://arxiv.org/abs/2307.04007).
An advantage of this breakdown is that no additional fits need to be run as the breakdown is extracted exclusively from the covariance matrix created during the `f` step.
Additionally, this approach yields uncertainties that can be added in quadrature to combined multiple sources.
However, the approach only works in a Gaussian approximation.

## Decomposition
The impact of a given NP on a given POI is estimated by reading the right element of the covariance matrix.
The impact, $I$, on a POI $a$ from a NP $n$ is calculated as
$$
I = \sigma_{total}^{a} C_{a,n} \sigma^{n},
$$
where, $\sigma_{total}^{a}$ is the total uncertainty of the POI $a$, $C_{a,n}$ is the correlation between the POI and the NP, while $\sigma^{n}$ represents the uncertainty on the NP $n$.
The impact value represents conceptually the same impact of a NP on a POI as used in the standard ranking, but it might be different numerically (especially for constrained and/or pulled NPs).

The impact from several NPs can be added in quadrature to get the impact from a given group, similarly to the grouped impact run during the `i` step.
Adding together the impact of all NPs gives the total systematic uncertainty which can then be subtracted (in quadrature) from the total uncertainty to get statistical uncertainty.
Note that, in general, the statistical uncertainty obtained in this may differ (will be larger) from the one obtained via the `i` step.
TRExFitter automatically produces several files with the breakdown using the covariance matrix as it comes at almost no computational cost.

## Total breakdown
A txt file in the `Fits/`folder, named `{JobName}_errDecomp_{POIName}.txt` will be created for all POIs defined in the config.
The file contains the impact of all NPs as well as several grouped categories, e.g.

```
TOT_ERROR 0.437511  0.433619  -0.442226
STAT_ERROR  0.389023  0.385406  -0.393368
SYST_ERROR  0.196187  0.194636  -0.198111
MCSTAT_ERROR  0.0398508 0.0400627 -0.0397169
TOTSYST_ERROR 0.200193  0.198716  -0.202053
STAT_ERR_NO_NF  0.388248  0.384684  -0.392552
NF_ERROR  0.0245439 0.0235756 -0.0253291
```

Let us explain the individual categories. `TOT_ERROR` is the total uncertainty on the POI, the three columns represent the symmetrised uncertainty, up and down uncertainty.
`SYST_ERROR` represents the combined uncertainty of all NPs (excluding NormFactors) that are not MC stat uncertainty (i.e. gammas). `MCSTAT_ERROR` represents the MC statistical uncertainty (gammas), while `TOTSYST_ERROR` corresponds to `SYST_ERROR` and `MCSTAT_ERROR` added in quadrature.
`STAT_ERROR` is obtained by subtracting (in quadrature) `TOTSYST_ERROR` from `TOT_ERROR`.
`NF_ERROR` represents the uncertainty from all NormFactors and `STAT_ERR_NO_NF` is calculated by subtracting `NF_ERROR` from `STAT_ERROR`.

Please note, the asymmetric uncertainties are obtained only when the fit uncertainty can be asymmetric, when MINOS calculation is used.

The stat. vs syst. breakdown will also be printed to the terminal, e.g.:
```
=== INFO::TRExFit::PerformFit: ----------------------- -------------------------- -----------------------
=== INFO::TRExFit::PerformFit: -----------------------     ERROR DECOMPOSITION    -----------------------
=== INFO::TRExFit::PerformFit:   POI :  +/-tot.err  (+/-stat  +/-syst)
=== INFO::TRExFit::PerformFit: ----------------------- -------------------------- -----------------------
=== INFO::TRExFit::PerformFit:   mu_XS_ttH :  +/-0.437511  (+/-0.389023  +/-0.200193)
=== INFO::TRExFit::PerformFit:   Full breakdown will be written to file in the Fits/ folder.
=== INFO::TRExFit::PerformFit: ----------------------- -------------------------- -----------------------
```

The breakdown is displayed as a "ranking-style" plot (see below).
This plot is also automatically produced.
Note that this plot does not have to agree with the plot produced during the ranking step, see [Ranking](ranking.md).
However, in case of no constraint and no pulls these two plots should generally look similar.
![Ranking using breakdown](img/Ranking_breakdown.png)

## Grouped breakdown
Similarly to the [total breakdown](#total-breakdown), grouped categories of uncertainties are created by summing in quadrature the right parameters.
A txt file named `{JobName}_group_errDecomp_{POIName}.txt` will be created in the `Fits/` folder for each POI.
The file can look like this:
```
Instrumental    0.0437912  ( +0.0434016, -0.0442631 )
Theory    0.191237  ( +0.189536, -0.193298 )
Gammas    0.0398508  ( +0.0400627, -0.0397169 )
FullSyst    0.200193  ( +0.198526, -0.20224 )
```
Which has the same format as the grouped impact txt file.

## Ranking by shifting Global Observables
A ranking plot that slightly differs in style from the ranking plot obtained from the `r` step will be automatically created from the full breakdown.
The ranking plot is located in the main job folder and is called `Ranking_{POI}_Breakdown_Ranking`.
The plot is automatically produced during the `f` step.
There is, however, an alternative way to produce the ranking (and the gruped impact) that is also described in the referenced paper.
This approach relies on running a fit for each NP where instead of fixing a given NP to $\pm\sigma$ as is done in the commonly used [ranking](ranking.md), no parameters are fixed and instead the Global Observables (the values representing the points at which the constraint terms in the likelihood are evaluated) are shifted to `+-1` and the impact on the POI is checked.
This approach should yield the same results described in the [decomposition](#decomposition) chapter, but this approach can be used as a cross-check.
To run the ranking with shifted GOs, you need to set `ShiftGlobalObservablesInRanking: TRUE` in the `Fit` block and run the `r` step in the usual way.
A grouped impact table will also be generated from these values that should agree with the values from [grouped breakdown](#grouped-breakdown).

The style of the ranking plot using the covariance matrix breakdown or the shift of the GOs is shown below.
It is important to note that there is no "pre-fit" ranking available in this approach.
In a fully Gaussian case (and precise numerical calculation), the ranking produced by the shifting og GOs and the ranking from the covaraince matrix (above) should match.

![Ranking using breakdown](img/Ranking_shifted_GO.png)
