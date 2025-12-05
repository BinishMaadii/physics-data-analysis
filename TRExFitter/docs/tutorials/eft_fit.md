
<table border="0" >
<tr>
<td><h1 style="font-size:3em;"><b>Welcome to the EFTRExFitter Tutorial!</b></h1><p style="font-size:1.5em;">In this tutorial we hope to introduce you to the basics of the EFT extension to <code>TRExFitter</code>: <b><code>EFTRExFitter</code></b></p></td>
<td><img src="../img/EFT/EFTREx_logo.png"></img></td>
</tr>
</table>

<h2> Table of Contents </h2>

1.  [Prerequisites](#prerequisites)
2.  [Intro to EFTRExFitter](#introduction-to-eftrexfitter)
3.  [Setup](#setup)    
4.  [Example SM analysis TRExFitter config file](#example-sm-analysis-trexfitter-config-file)
5.  [Running the SM statistical analysis](#running-the-sm-statistical-analysis)
6.  [Building up an EFTRExFitter config file](#building-up-an-eftrexfitter-config-file)
    1. [EFT samples](#eft-samples)
    2. [EFT parametrisations](#eft-parametrisations)
    3. [Example of EFTViz](#example-of-eftviz)
7.  [Running the EFT statistical analysis](#running-the-eft-statistical-analysis)
    1. [1 process 1 EFT operator ](#1-process-1-eft-operator)
    2. [2 processes 1 EFT operator ](#2-processes-1-eft-operator)
    3. [2 processes 2 EFT operators ](#2-processes-2-eft-operators)
    4. [Adding EFT cross-terms ](#adding-eft-cross-terms)
    5. [Performing a linear term only EFT fit ](#performing-a-linear-term-only-eft-fit)
8.  [Common mistakes and known issues with EFTRExFitter](#common-mistakes-and-known-issues-with-eftrexfitter)


## Prerequisites

This tutorial is aimed to be self-contained but there are some prerequisites:

- You will need a working lxplus account, with X window forwarding or some other way to view the plots produced.
- We do not aim to fully introduce the concept/phenomenology of Effective Field Theories (EFTs), for a good introduction see the Top+X EFT roadmap document [here](https://atlas.web.cern.ch/Atlas/GROUPS/PHYSICS/PUBNOTES/ATL-PHYS-PUB-2023-030/).
- This tutorial focuses on the EFT extension to `TRExFitter`. If you are not already familiar with `TRExFitter` please, before this tutorial, look at the ATLAS software tutorial `TRExFitter` hands-on session [here](https://indico.cern.ch/event/1209931/).


## Introduction to EFTRExFitter

!!! abstract "In this session you will..."
    - Learn the basics of how EFT effects can be parameterised in `TRExFitter`
    - Understand how to modify a SM fit to an EFT fit
    - Know what diagnostic plots are available to visualise the effects of the EFT operators
    - Know how to include EFT effects from multiple processes and multiple operators
    

What we refer to as `EFTRExFitter` is an extension to `TRExFitter`
which allows simple conversion of an analysis to get EFT
sensitivity. It automates the process of creating EFT
parametrisations, the change in a process yield based on EFT Wilson
coefficient (WC) variations, and therefore allows to make these WCs the
parameter(s) of interest in a fit. This extension is fully embedded
into `TRExFitter` and benefits strongly from the functionality and
flexility already built into it.

!!! tip
    For trouble-shooting please contact the [Mattermost
    channel](https://mattermost.web.cern.ch/trexsupport/channels/efttrexfitter).

## Setup

The following setup is suitable for any lxplus-like machine that has
access to `cvmfs`. We will be using `TRExFitter` for a simple
statistical analysis, firstly for Standard Model (SM) style fits and
then for setting limits on Effective Field Theory (EFT) operators.

To setup `TRExFitter` please just follow the guidelines from the main [TRExFitter documentation page](https://trexfitter-docs.web.cern.ch/trexfitter-docs/setup/#building-trexfitter-from-source), but **please stop when you reach the "Compiling the code" section** as this is not needed.

For now we also need a more recent version of `StatAnalysis`:

```{ .bash .copy}
cd TRExFitter
asetup StatAnalysis,0.4.3,here
```


Now you should have access to the `trex-fitter` binary:


```{ .bash .copy}
which trex-fitter
```

!!! note
    The next time you come back, with a fresh terminal, you can just setup the same environment by sourcing the `setup.sh` script:
    ```
    cd TRExFitter/
    source setup.sh
    ```



## Example SM analysis TRExFitter config file

This tutorial is going to focus on the $t\bar{t}Wj_{EW}$ analysis. This
analysis has a SM measurement of the signal strength and an EFT
interpretation trying to exploit the naturally strong energy growth of
some operators in the unique $tW$-scattering contribution to the
process.

These Feynman diagrams give an idea of the production mode of the
signal and main background:

| Signal $t\bar{t}Wj_{EW}$ | Background $t\bar{t}W$ QCD |
|--------|--------|
|![signal diag](img/EFT/fig_01d.png)|![ttW bkg diag](img/EFT/fig_01a.png)|


The main backgrounds are from $t\bar{t}W$ QCD, $t\bar{t}Z$, diboson and fake
leptons. There are dedicated control regions for these and the first
three have dedicated free-floating normalisation factors in the fit:

| Pie chart | 
|--------|
|![Pie](img/EFT/EFTRExFitter_Tutorial_SM_Fit/PieChart.png)|

The $t\bar{t}Wj_{EW}$ signal can be separated from the $t\bar{t}W$ QCD background by
exploiting the fact that signal events typically have a forward
jet. This SM fit signal region is therefore binned in the
pseudorapidity difference between the most forward jet and the highest
pT central jet:

| Signal region |
|--------|
|![SR observable](img/EFT/EFTRExFitter_Tutorial_SM_Fit/Plots/sr_deltaEta.png)|

## Running the SM statistical analysis

Run the SM fit. The parameter of interest is the $t\bar{t}Wj_{EW}$ signal strength.
```{ .bash .copy}
trex-fitter wdf config/EFTRExFitter_Tutorial_SM_Fit.config
```

!!! note
    Note that in the examples in this tutorial we have run the `TRExFitter` `n` step for you to create the Histograms files. This is just to keep the tutorial short, but the configs do work running the `n` step too if you have the input ntuples to give you a realistic example of how this might look.

!!! example "Exercise"
    Now can you find in the log file the uncertainty on the $\mu(t\bar{t}W_{EW})$ signal strength?

??? success "Solution"
    From the log printout to the terminal you should be able to see the following lines:
    ```
     ******************************************************************************************************
     Minuit2Minimizer::GetMinosError - Run MINOS UPPER error for parameter #34 : mu_ttW_EW using max-calls 19000, tolerance 0.01
     Minos: Lower error for parameter mu_ttW_EW  :  -1.71111
     Minos: Upper error for parameter mu_ttW_EW  :  1.75977
    ```
    This shows that the fitted signal strength has an uncertainty of
    ~170%. This is quite large! But it's expected as the cross section
    for $t\bar{t}Wj_{EW}$ is quite small and it's still hard to see.



`TRExFitter` always gives lots of useful diagnostic plots to show what
the fit is doing. These are in the output directory
`test/inputs/EFT/EFTRExFitter_Tutorial_SM_Fit`. In the table below you
can see the `NormFactors.png` and `CorrMatrix.png` plots.

Here you can again see the uncertainty of $\pm1.7$ on fitted signal
strength and the correlation matrix demonstrates that it is hard to
separate the signal from the $t\bar{t}W$ QCD background.


| Norm Factors | Correlations |
|--------|--------|
|![SM NormFactors](img/EFT/EFTRExFitter_Tutorial_SM_Fit/NormFactors.png)|![SM Correlations](img/EFT/EFTRExFitter_Tutorial_SM_Fit/CorrMatrix.png)|


However, it's still possible to get good EFT sensitivity from this
process, so this is where we will focus our attention for the
remainder of the tutorial!



## Building up an EFTRExFitter config file

It's time to start setting up an `EFTRExFitter` config for a real life
EFT fit!  Before diving in it's useful to revisit the inner workings
of `EFTRExFitter` which is built upon a few main steps:

- EFT Samples
- EFT parametrisations
- EFT parameters in the fit

Working backwards, the final end product is a fit with EFT WC(s) that freely float and are constrained by the data to
either indicate the presence of new physics(!) or demonstrate
compatibility in the SM and set limits of possible new
physics. To extract this sensitivity a `NormFactor` is defined per EFT WC being considered.

To define the change in expected cross section from the EFT
variation(s) each "signal" sample and bin in the fit has a dedicated
scaling factor which only scales that sample and bin based on its EFT
parametrisation.

These scaling factors are extracted using N-dimensional quadratic
parametrisations to capture the linear (interference) and quadratic
(pure EFT) contributions from each EFT operator as a function of the
WCs.


We'll now go through these steps in more detail!


### EFT samples

The first step is to modify the `SIGNAL` `Sample` blocks from the SM
fit to turn them into "EFT SM Reference" samples to be scaled by the
EFT parametrisation scale factors. This can be done as follows:

<table border="0" >
<tr>
<th>Before - Standard Model fit:</th>
<th>After - EFT fit:</th>
</tr>
<tr>
<td>

```{ .yaml .copy}
Sample: "ttW_EW"
  Type: SIGNAL 
  Title: "t#bar{t}W EW"
  FillColor: 0
  LineColor: 1
  NtupleFiles: "700205d","700205a","700205e"
  MCweight: "weight_nominal"
```

</td>
<td>

```{ .yaml .copy}
Sample: "ttW_EW"
  Type: EFT
  EFTSMReference: "NONE"
  Title: "t#bar{t}W EW"
  FillColor: 0
  LineColor: 1
  NtupleFiles: "700205d","700205a","700205e"
  MCweight: "weight_nominal"
```

</td>
 </tr>
</table>

!!! note
    The important settings are `Type: EFT` and `EFTSMReference: "NONE"`
    which combined tell `EFTRExFitter` that this is the "SM reference
    sample" which all EFT variations for this process should be scaled from. The setting
    `Type: EFT` indicates that this sample is important for the EFT fit
    and `EFTSMReference: "NONE"` indicates that this *is* the SM
    reference sample (because it does not point to another sample).

Next the “EFT Variation Samples” that will define the EFT
parametrisations need to be created.  Each of the samples corresponds
to a variation of either one (linear or quadratic) or two (cross-term)
EFT operators for a given EFT WC point, e.g. $c$=-10, -5, 0 (SM), 5,
10.  For this analysis our first EFT operator of interest is $O_{Ht}$, with WC $c_{Ht}$ (`cHt`). Samples for this EFT operator are defined
as follows:


```{ .yaml .copy}
Sample: "EFT_ttW_EW_cHtm5"
  Type: EFT
  EFTSMReference: "ttW_EW"
  EFTParam: "cHt + cHt^2"
  EFTTitle: "cHt=c_{Ht}"
  EFTValue: "cHt=-5.0"
  NtupleFiles: "EFT/516250d","EFT/516250a","EFT/516250e"
  MCweight: "weight_nominal*mc_generator_weights[276]/mc_generator_weights[0]"
  MultiplyBy: "ttW_EW_NLO_GHOST"
  DivideBy: "ttW_EW_LO_GHOST"
```

!!! note
    You can see that again the sample is labelled as `Type: EFT` but
    an important thing to note is that now the `EFTSMReference` is
    set to `"ttW_EW"`, the signal sample we just modified to be an "EFT
    reference sample", which tells `EFTRExFitter` that this is an EFT
    variation for that "signal" sample. 

Then it can be seen that each EFT Sample has a `EFTParam` setting,
this defines the name of the EFT WC (`cHt`) and also
what coupling order the contribution is (linear/quadratic), in this
case we have the linear and quadratic terms (`"cHt + cHt^2"`).

The `EFTTitle` setting just sets and nicely formatted name for this
WC.

`EFTValue` sets the WC value (in this case `"cHt=-5.0"`).

You can see that the `MCweight` parameter is now mulitplied by a
specific element of the `mc_generator_weights` vector:
`mc_generator_weights[276]`. This is the weight corresponding to the
specific EFT variation of the dedicated EFT sample being used
here. When you build EFT samples for your analysis you need to match
up what is included in the generator and the settings in this EFT
`Sample` block. For example, if you use separate samples rather than
weights you would need to change the `NtupleFiles` parameter. If your
sample only include linear contributions you would have to modify the
`EFTParam` value to `"cHt"` (rather than `"cHt + cHt^2"`).

!!! tip
    Typically our EFT samples are generated using the `MadGraph5_aMC@NLO` generator, often using a reweighting strategy as it is more efficient. Usually, in the Top Wg, the `SMEFTsim` EFT model is used, but sometimes, especially in older samples, you will also see the `dim6top` model. In the Higgs WG it is also common for samples to use the `SMEFTatNLO` model. There is much more information for Top WG-specific recommendations in the Top+X combinations and EFT interpretations [PUB note](https://atlas.web.cern.ch/Atlas/GROUPS/PHYSICS/PUBNOTES/ATL-PHYS-PUB-2023-030/).

!!! warning
    **It is important that these samples `Type: EFT` samples
    (without `EFTSMReference: "NONE"`) are defined *after* the `GHOST`
    Samples but *before* the normal Sample blocks.**

!!! note
    Note also that in this example there are `MultiplyBy` and `DivideBy`
    settings for the EFT sample. This is to normalise the EFT variations
    to the nominal SM signal sample bin-by-bin which is important
    especially when your SM signal is generated with a different generator
    and/or a more precise setup than the EFT sample. In this case the
    $t\bar{t}Wj_{EW}$ is SM signal is also LO accurate, but it is generated with
    `Sherpa`. In the case, later on, of the $t\bar{t}Z$ samples the SM signal is
    generated at NLO accuracy (whereas the EFT is LO). Therefore it's
    important to normalise these correctly, this is also the
    recommendation of the [Top+X EFT roadmap document](https://atlas.web.cern.ch/Atlas/GROUPS/PHYSICS/PUBNOTES/ATL-PHYS-PUB-2023-030/). To do so we create two `GHOST` samples, one
    for the SM signal sample and one for the SM (WC = 0)
    prediction from the LO EFT sample. Then by multiplying by the former
    and dividing by the latter, we effectively apply a bin-by-bin k-factor
    to the EFT variations.

!!! example "Exercise"
    For the full EFT parametrisation we need several EFT WC points per operator and per signal sample. In this case
    for $t\bar{t}Wj_{EW}$ we have coupling values in the EFT samples for `cHt`, so
    we make six copies of the `Sample` block above for those:

    - `EFT_ttW_EW_cHtm5`: `"cHt=-5.0"`: `mc_generator_weights[276]`
    - `EFT_ttW_EW_cHtp5`: `"cHt=5.0"`: `mc_generator_weights[281]`
    - `EFT_ttW_EW_cHtm2`: `"cHt=-2.0"`: `mc_generator_weights[277]`
    - `EFT_ttW_EW_cHtp2`: `"cHt=2.0"`: `mc_generator_weights[280]`
    - `EFT_ttW_EW_cHtm1`: `"cHt=-1.0"`: `mc_generator_weights[278]`
    - `EFT_ttW_EW_cHtp1`: `"cHt=1.0"`: `mc_generator_weights[279]`
    


    The implementation is started for you above in `config/EFTRExFitter_Tutorial_EFT_ttWjcHt_TEMPLATE.config` for `EFT_ttW_EW_cHtm5`, but you need to add the rest where it says `%%FILL YOUR EFT SAMPLES HERE!%%`.
 
??? success "Solution"
    Once you are done they should look like this:
    ```yaml
    Sample: "EFT_ttW_EW_cHtm5"
      Type: EFT
      MultiplyBy: "ttW_EW_NLO_GHOST"
      DivideBy: "ttW_EW_LO_GHOST"
      EFTSMReference: "ttW_EW"
      EFTTitle: "cHt=c_{Ht}"
      EFTParam: "cHt + cHt^2"
      EFTValue: "cHt=-5.0"
      NtupleFiles: "EFT/516250d","EFT/516250a","EFT/516250e"
      MCweight: "weight_nominal*mc_generator_weights[276]/mc_generator_weights[0]"
    
    Sample: "EFT_ttW_EW_cHtp5"
      Type: EFT
      MultiplyBy: "ttW_EW_NLO_GHOST"
      DivideBy: "ttW_EW_LO_GHOST"
      EFTSMReference: "ttW_EW"
      EFTTitle: "cHt=c_{Ht}"
      EFTParam: "cHt + cHt^2"
      EFTValue: "cHt=+5.0"
      NtupleFiles: "EFT/516250d","EFT/516250a","EFT/516250e"
      MCweight: "weight_nominal*mc_generator_weights[281]/mc_generator_weights[0]"

    Sample: "EFT_ttW_EW_cHtm2"
      Type: EFT
      MultiplyBy: "ttW_EW_NLO_GHOST"
      DivideBy: "ttW_EW_LO_GHOST"
      EFTSMReference: "ttW_EW"
      EFTTitle: "cHt=c_{Ht}"
      EFTParam: "cHt + cHt^2"
      EFTValue: "cHt=-2.0"
      NtupleFiles: "EFT/516250d","EFT/516250a","EFT/516250e"
      MCweight: "weight_nominal*mc_generator_weights[277]/mc_generator_weights[0]"
    
    Sample: "EFT_ttW_EW_cHtp2"
      Type: EFT
      MultiplyBy: "ttW_EW_NLO_GHOST"
      DivideBy: "ttW_EW_LO_GHOST"
      EFTSMReference: "ttW_EW"
      EFTTitle: "cHt=c_{Ht}"
      EFTParam: "cHt + cHt^2"
      EFTValue: "cHt=+2.0"
      NtupleFiles: "EFT/516250d","EFT/516250a","EFT/516250e"
      MCweight: "weight_nominal*mc_generator_weights[280]/mc_generator_weights[0]"

    Sample: "EFT_ttW_EW_cHtm1"
      Type: EFT
      MultiplyBy: "ttW_EW_NLO_GHOST"
      DivideBy: "ttW_EW_LO_GHOST"
      EFTSMReference: "ttW_EW"
      EFTTitle: "cHt=c_{Ht}"
      EFTParam: "cHt + cHt^2"
      EFTValue: "cHt=-1.0"
      NtupleFiles: "EFT/516250d","EFT/516250a","EFT/516250e"
      MCweight: "weight_nominal*mc_generator_weights[278]/mc_generator_weights[0]"
    
    Sample: "EFT_ttW_EW_cHtp1"
      Type: EFT
      MultiplyBy: "ttW_EW_NLO_GHOST"
      DivideBy: "ttW_EW_LO_GHOST"
      EFTSMReference: "ttW_EW"
      EFTTitle: "cHt=c_{Ht}"
      EFTParam: "cHt + cHt^2"
      EFTValue: "cHt=+1.0"
      NtupleFiles: "EFT/516250d","EFT/516250a","EFT/516250e"
      MCweight: "weight_nominal*mc_generator_weights[279]/mc_generator_weights[0]"    
    ```



### EFT parametrisations

The next thing to do for the parametrisation is to define the WCs needed in the fit. Typically these replace the signal
strengths from the SM fit. For example:

<table border="0" >
<tr>
<th>Before - Standard Model fit:</th>
<th>After - EFT fit:</th>
</tr>
<tr>
<td>

```{ .yaml .copy}
NormFactor: "mu_ttW_EW"
  Samples: ttW_EW
  Title: "#mu_{t#bar{t}W EW}"
  Nominal: 1.0
  Min: -10.0 
  Max: 10.0
```

</td>
<td>

```{ .yaml .copy}
NormFactor: "cHt"
  Title: "c_{Ht}"
  Category: EFT
  Exclude: *
  Nominal: 0.0
  Min: -100.0
  Max: 100.0
```

</td>
 </tr>
</table>

!!! note
    The line `Exclude: *` here is needed to make sure that the this `NormFactor` is not directly attached to any samples, and that the dependence is only coming through the per-bin EFT scale factor expressions. However it is still required to be added in the config like this.

**Now we're ready to derive the per-bin and per-sample EFT cross
section parametrisations!** :partying_face:

This is a N-dimensional fit (N==number of
WCs) per bin, per sample. The exact functional form of
the fit is automatically extracted for you, built up from the EFT
samples in the config file.

To extract the EFT parametrisations you need to run the `e` (EFT) step of `TRExFitter`:

```{ .bash .copy}
trex-fitter e config/EFTRExFitter_Tutorial_EFT_ttWjcHt_TEMPLATE.config
```

This produces plots to show the yield changes of the different EFT operators and WCs, yours should be in `test/inputs/EFT/EFTRExFitter_Tutorial_EFT_ttWjcHt/EFT/<region>_<proc>_<EFT>.png`.


!!! example "Exercise"
    Find the figure that shows the effect on the yields of $t\bar{t}Wj_{EW}$ from variations of $c_{Ht}$ in the SR.
    
??? success "Solution"
    You should have a figure `SR_lep_pt_0_ttW_EW_cHt_cHt2.png` that looks like this:

    | Yields |
    |--------|
    |![Raw EFT Yield changes](img/EFT/EFTRExFitter_Tutorial_EFT_ttWjcHt/EFT/SR_lep_pt_0_ttW_EW_cHt_cHt2.png)|


From the log of the run you can see `EFTRExFitter` extracting the information it needs:

- EFT WCs
- Their order (linear/quadratic/cross-term)
- The corresponding functional form for the EFT parametrisation
- What values samples have been provided for

Here is an extract from the log file showing the first steps:

```
Processing EFT inputs and fitting to get parametrisation...
=== INFO::EFTProcessor::PrintCoeffMap: ------------------------------------------------------------------------
=== INFO::EFTProcessor::PrintCoeffMap: f(x[]) = [0] + [1]*x[0] + [2]*x[0]*x[0]
=== INFO::EFTProcessor::PrintCoeffMap:
=== INFO::EFTProcessor::PrintCoeffMap: x[0] : cHt
=== INFO::EFTProcessor::PrintCoeffMap:
=== INFO::EFTProcessor::PrintCoeffMap: [0] = 0
=== INFO::EFTProcessor::PrintCoeffMap: [1] coefficient for:
=== INFO::EFTProcessor::PrintCoeffMap:       cHt^1
=== INFO::EFTProcessor::PrintCoeffMap: [2] coefficient for:
=== INFO::EFTProcessor::PrintCoeffMap:       cHt^2
=== INFO::EFTProcessor::PrintCoeffMap: ------------------------------------------------------------------------
=== INFO::EFTProcessor::PrintValuesMap: ------------------------------------------------------------------------
=== INFO::EFTProcessor::PrintValuesMap: Parameters  : x[0]
=== INFO::EFTProcessor::PrintValuesMap: Coefficients: cHt
=== INFO::EFTProcessor::PrintValuesMap: Parameter   : -5.000000 EFT_ttW_EW_cHtm5
=== INFO::EFTProcessor::PrintValuesMap: Parameter   : -2.000000 EFT_ttW_EW_cHtm2
=== INFO::EFTProcessor::PrintValuesMap: Parameter   : -1.000000 EFT_ttW_EW_cHtm1
=== INFO::EFTProcessor::PrintValuesMap: Parameter   : 1.000000  EFT_ttW_EW_cHtp1
=== INFO::EFTProcessor::PrintValuesMap: Parameter   : 2.000000  EFT_ttW_EW_cHtp2
=== INFO::EFTProcessor::PrintValuesMap: Parameter   : 5.000000  EFT_ttW_EW_cHtp5
=== INFO::EFTProcessor::PrintValuesMap: ------------------------------------------------------------------------
```

Then the fits are performed to extract the coefficient values for each term in the EFT parametrisation function.
For example for the last bin of the SR with `DEBUG: 2` you will see the following:

```
=== DEBUG::EFTProcessor::FitEFTInputs:     Bin: 3
=== DEBUG::EFTProcessor::FitEFTInputs: N Variations: 7 N Operators: 1
=== DEBUG::EFTProcessor::FitEFTInputs:       Reading in EFT variation: EFT_ttW_EW_cHtm5
=== DEBUG::EFTProcessor::FitEFTInputs:       Reading in EFT variation: EFT_ttW_EW_cHtm2
=== DEBUG::EFTProcessor::FitEFTInputs:       Reading in EFT variation: EFT_ttW_EW_cHtm1
=== DEBUG::EFTProcessor::FitEFTInputs:       Reading in EFT variation: EFT_ttW_EW_cHtp1
=== DEBUG::EFTProcessor::FitEFTInputs:       Reading in EFT variation: EFT_ttW_EW_cHtp2
=== DEBUG::EFTProcessor::FitEFTInputs:       Reading in EFT variation: EFT_ttW_EW_cHtp5
=== DEBUG::EFTProcessor::FitEFTInputs:       - Fitting using Function: [0] + [1]*x[0] + [2]*x[0]*x[0]
=== DEBUG::EFTProcessor::FitEFTInputs: N par: 3
=== DEBUG::EFTProcessor::FitEFTInputs: N dim: 1
=== DEBUG::EFTProcessor::FitEFTInputs:       - Running fit...
=== DEBUG::EFTProcessor::FitEFTInputs:       - Fit results:

****************************************
Minimizer is Minuit / Migrad
Chi2                      =  5.01857e-16
NDf                       =            4
Edm                       =  1.15164e-29
NCalls                    =           67
p0                        =            1   +/-   0.0445816
p1                        =   0.00384437   +/-   0.0361203
p2                        =     0.154621   +/-   0.0137584
=== DEBUG::EFTProcessor::FitEFTInputs:         - 1D fit results:
=== DEBUG::EFTProcessor::FitEFTInputs:           [0] + [1]*x[0] + [2]*x[0]*x[0]
=== DEBUG::EFTProcessor::FitEFTInputs:            [0] (=[0]): 1.00
=== DEBUG::EFTProcessor::FitEFTInputs:            [1] (=[1]): 0.00
=== DEBUG::EFTProcessor::FitEFTInputs:            [2] (=[2]): 0.15
```

These are the coefficients for the per-bin per-sample scale factors based on the functional form derived from the fits above.

!!! example "Exercise"
    You can see the results of these fits for each bin of the SR observable in the `test/inputs/EFT/EFTRExFitter_Tutorial_EFT_ttWjcHt/EFT/Fits_*` plots. Find the figure that shows the per-bin EFT parametrisation on the yields of $t\bar{t}Wj_{EW}$ from variations of $c_{Ht}$ in the SR.

??? success "Solution"
    You should have the figure `Fits_SR_lep_pt_0_ttW_EW_cHt.png` that looks something like this:

    | Parametrisations |
    |--------|
    | ![Relative EFT dependence and parametrisation](img/EFT/EFTRExFitter_Tutorial_EFT_ttWjcHt/EFT/Fits_SR_lep_pt_0_ttW_EW_cHt.png)|


Then these coefficient values are passed to a text file (`EFT/EFT_Fit_results_ttW_EW.txt`) to be used later in the fit:

```
NORMFACTORS 0 cHt cHt*cHt
Expression_muEFT_ttW_EW_SR_lep_pt_0_bin0  1  0.0425186  0.0176946
Expression_muEFT_ttW_EW_SR_lep_pt_0_bin1  1  0.0401584  0.0310917
Expression_muEFT_ttW_EW_SR_lep_pt_0_bin2  1  0.0321472  0.0493423
Expression_muEFT_ttW_EW_SR_lep_pt_0_bin3  1  0.00390923  0.154624
...
```


### Example of EFTViz

[EFTViz](https://gitlab.cern.ch/mcfayden/eftviz/) is a python-based tool to extract the EFT sensitivity from
(EFT)TRExFitter outputs, like the text `EFT_Fit_results_*.txt` file
you just made, and make nice visualisations of them.

You need to check out this package:

```{ .bash .copy}
git clone ssh://git@gitlab.cern.ch:7999/mcfayden/eftviz.git
```

What `EFTViz` tries to do is to visualise the size of the EFT signal from different operators in different region bins for different processes. It can also calculate the significance of these signals (using a simple $S/\sqrt{B}$ calculation).

!!! note
    An important note about how `EFTViz` works is that it needs several pieces of input information:
    
    1. Which processes are considered signals (using the `signals.txt` file)
    2. Which processes are considered backgrounds (using the `backgrounds.txt` file)
    3. What are the EFT parametrisations from the `trex-fitter e <config>` step (pointing to the `TRExFitter` output directory)
    4. What are the background yields from the `trex-fitter n <config>` step (also pointing to the `TRExFitter` output directory)
    5. Which EFT operators are considerd and how to determine the EFT "signal" size. The signal size must be calculated for a given WC value for each operator, this is chosen to use the current best limits on each operator for this (these are passed via the `operator_limits.txt` file)

    More details can be found in the [git repo](https://gitlab.cern.ch/mcfayden/eftviz/).


!!! example "Exercise"
    One of the files needed for `EFTViz` is `test/inputs/EFT/EFTRExFitter_Tutorial_EFT_ttWjcHt/EFT/EFT_Fit_results_ttW_EW.txt` files:

    ```
    NORMFACTORS 0 cHt cHt*cHt
    Expression_muEFT_ttW_EW_SR_lep_pt_0_bin0  1  0.0425186  0.0176946
    Expression_muEFT_ttW_EW_SR_lep_pt_0_bin1  1  0.0401584  0.0310917
    Expression_muEFT_ttW_EW_SR_lep_pt_0_bin2  1  0.0321472  0.0493423
    Expression_muEFT_ttW_EW_SR_lep_pt_0_bin3  1  0.00390923  0.154624
    ...
    ```
    But do you understand what the first line corresponds to?

??? success "Solution"
    This is just explaining that the parametrisation includes linear (`cHt`) and  quadratic (`cHt*cHt`) terms on top of the SM case (`0`).

    This means that for the first bin of the SR the coefficient for the linear term is 0.0425186 and the coefficient for the quadratic term is 0.0176946.

Now you're ready to run a very simple example for this configuration. All the hard work is done with the `eftviz/analyse.py` script. You can get a quick overview of how the script is run from the `--help` option:

```{ .bash .copy}
./eftviz/analyse.py --help
```

For our example you need to pass the two required arguments: the folder containing the output of the `TRExFitter` run, `test/inputs/EFT/EFTRExFitter_Tutorial_EFT_ttWjcHt`; and the name of the run, `EFTRExFitter_Tutorial_EFT_ttWjcHt`. For this example you also need to pass it the `-i` option to point to the folder containing the input files mentioned above (`signals.txt`, `backgrounds.txt` and `operator_limits.txt` files - for this example these are provided for you in the `test/inputs/EFT/eftviz` folder, one for each example config in the tutorial).
Then your ready to go with the following command:

```{ .bash .copy}
./eftviz/analyse.py -i test/inputs/EFT/eftviz/EFTRExFitter_Tutorial_EFT_ttWjcHt/ test/inputs/EFT/EFTRExFitter_Tutorial_EFT_ttWjcHt EFTRExFitter_Tutorial_EFT_ttWjcHt
```

Which should give the following plots (and several more) in the `test/inputs/EFT/EFTRExFitter_Tutorial_EFT_ttWjcHt/EFT/EFTViz/` directory:

| Absolute yield change `2D_dabs_yield_quadratic_EFT_process_eftlims.png` | S/sqrt(B) of EFT signal `2D_dabspull_yield_quadratic_EFT_process_eftlims.png` |
|--------|--------|
|![Absolute EFT yield change](img/EFT/EFTRExFitter_Tutorial_EFT_ttWjcHt/EFT/EFTViz/2D_dabs_yield_quadratic_EFT_process_eftlims.png) | ![Significance of EFTsignal](img/EFT/EFTRExFitter_Tutorial_EFT_ttWjcHt/EFT/EFTViz/2D_dabspull_yield_quadratic_EFT_process_eftlims.png)|

This helps to visualise the size of the effect of each EFT variation
and an estimated significance for each bin. The idea is to show which
bins are most sensitive, in this analysis it can be seen that the
majority of the sensitivity comes from the signal region as expected
and is larger at higher lepton $p_T$, which is expected due to the
energy growth of the EFT contribution for this operator.


</br>

## Running the EFT statistical analysis

**Now you're ready to run some fits to see how sensitive we really are to EFTs!**

The following examples start from a simple one-process one-EFT
operator fit to something more complicated with two processes and two
operators. This is designed to give you an idea of how EFT fits can
look between setting individual and marginalised limits and gives you
a chance to explore the more complex functionalities of
`EFTRExFitter`.

### 1 process 1 EFT operator

The first analysis configuration we're going to consider is one with a
single "signal EFT process" and a single EFT operator. The process is,
unsuprisingly, $t\bar{t}Wj_{EW}$, and the operator is $c_{Ht}$, i.e. the setup we
just put together in the example above.

Now we are going to run the fit with the `wdf` steps of `TRExFitter`, (for creating the workspace, drawing plots and fitting) with the following command:

```{ .bash .copy}
trex-fitter wdf config/EFTRExFitter_Tutorial_EFT_ttWjcHt_TEMPLATE.config
```

This will make the workspace, draw the prefit plots and perform the
fit. The outputs can all be found in
`test/inputs/EFT/EFTRExFitter_Tutorial_EFT_ttWjcHt/`.

The main results from this fit are shown in the table below, and to
help contextualise what's going on we compare the new EFT fit results
to the original SM analysis fit results.

| Fit type | Input | SM Results | EFT Results |
|--------|--------|--------|--------|
|SM|![SR observable](img/EFT/EFTRExFitter_Tutorial_SM_Fit/Plots/sr_deltaEta.png) | ![SM NormFactors](img/EFT/EFTRExFitter_Tutorial_SM_Fit/NormFactors.png)|
|EFT|![SR observable](img/EFT/EFTRExFitter_Tutorial_EFT_ttWjcHt/Plots/SR_lep_pt_0.png) | ![SM NormFactors](img/EFT/EFTRExFitter_Tutorial_EFT_ttWjcHt/NormFactors.png) | ![SM NormFactors](img/EFT/EFTRExFitter_Tutorial_EFT_ttWjcHt/EFTParams.png)|

!!! example "Exercise"
    What are the main differences you can see between the two fits?

??? success "Solution"
    The SM fit and EFT use different observables in the SR, this is because leading lepton pT gives better sensitivity to EFT
    effects than the delta eta observable used to separate $t\bar{t}Wj_{EW}$ from $t\bar{t}W$
    QCD in the SM fit.

    You can also observe that the floating signal strength in the SM fit is
    replaced by the floating EFT WC in the EFT fit.

The corresponding uncertainty on $c_{Ht}$ from the Asimov fit is
approximate ±4.7 - this corresponds to the 68% CL intervals in the
case of no EFT signal.

Another representation of this result can be seen from the negative
log likelihood scan for $c_{Ht}$, where the 68% CL comes from the
points passing through the y-axix dNLL value of 1:

| Likelihood scan |
|--------|
|![1D Likelihood scan](img/EFT/EFTRExFitter_Tutorial_EFT_ttWjcHt/LHoodPlots/NLLscan_cHt.png)|

**Congratulations! You've just extracted your first EFT sensitivity using `EFTRExFitter`!**


Before we move on let's take a quick moment to think what an EFT
signal in the data would could like. Here is a very simplified visualisation of what a
fit with EFT signal in the data could look like. The "Data" here is just the background expectation with a $c_{Ht}=6$ signal injected. You can see the data-MC discrepancy in the pre-fit plot, and the post-fit agreement with the $c_{Ht}=6$ value recovered!

| Prefit | Postfit | Norm Factors | 
|--------|--------|--------|
|![prefit](img/EFT/Injection/SR_preFit.png)|![postfit](img/EFT/Injection/SR_postFit.png)|![normfactors](img/EFT/Injection/NormFactors.png)|


Now we move on to more complex fits...

</br>

### 2 processes 1 EFT operator 

In this setup we add $t\bar{t}Z$ to the list of signal samples, it also has a dependence on $c_{Ht}$. This can be seen by running the `e` step for this new config:
```{ .bash .copy}
trex-fitter e config/EFTRExFitter_Tutorial_EFT_ttWjttZcHt.config
```

You can observe the difference in the log files:

```
Processing EFT inputs and fitting to get parametrisation...
=== INFO::EFTProcessor::PrintCoeffMap: ------------------------------------------------------------------------
=== INFO::EFTProcessor::PrintCoeffMap: f(x[]) = [0] + [1]*x[0] + [2]*x[0]*x[0]
=== INFO::EFTProcessor::PrintCoeffMap:
=== INFO::EFTProcessor::PrintCoeffMap: x[0] : cHt
=== INFO::EFTProcessor::PrintCoeffMap:
=== INFO::EFTProcessor::PrintCoeffMap: [0] = 0
=== INFO::EFTProcessor::PrintCoeffMap: [1] coefficient for:
=== INFO::EFTProcessor::PrintCoeffMap:       cHt^1
=== INFO::EFTProcessor::PrintCoeffMap: [2] coefficient for:
=== INFO::EFTProcessor::PrintCoeffMap:       cHt^2
=== INFO::EFTProcessor::PrintCoeffMap: ------------------------------------------------------------------------
=== INFO::EFTProcessor::PrintValuesMap: ------------------------------------------------------------------------
=== INFO::EFTProcessor::PrintValuesMap: Parameters  : x[0]
=== INFO::EFTProcessor::PrintValuesMap: Coefficients: cHt
=== INFO::EFTProcessor::PrintValuesMap: Parameter   : -5.000000 EFT_ttW_EW_cHtm5
=== INFO::EFTProcessor::PrintValuesMap: Parameter   : -2.000000 EFT_ttW_EW_cHtm2
=== INFO::EFTProcessor::PrintValuesMap: Parameter   : -1.000000 EFT_ttW_EW_cHtm1
=== INFO::EFTProcessor::PrintValuesMap: Parameter   : 1.000000  EFT_ttW_EW_cHtp1
=== INFO::EFTProcessor::PrintValuesMap: Parameter   : 2.000000  EFT_ttW_EW_cHtp2
=== INFO::EFTProcessor::PrintValuesMap: Parameter   : 5.000000  EFT_ttW_EW_cHtp5
=== INFO::EFTProcessor::PrintValuesMap: ------------------------------------------------------------------------
=== INFO::EFTProcessor::PrintCoeffMap: ------------------------------------------------------------------------
=== INFO::EFTProcessor::PrintValuesMap: ------------------------------------------------------------------------
=== INFO::EFTProcessor::PrintValuesMap: Parameters  : x[0]
=== INFO::EFTProcessor::PrintValuesMap: Coefficients: cHt
=== INFO::EFTProcessor::PrintValuesMap: Parameter   : -5.000000 EFT_ttZ_cHtm5
=== INFO::EFTProcessor::PrintValuesMap: Parameter   : -1.000000 EFT_ttZ_cHtm1
=== INFO::EFTProcessor::PrintValuesMap: Parameter   : 1.000000  EFT_ttZ_cHtp1
=== INFO::EFTProcessor::PrintValuesMap: Parameter   : 5.000000  EFT_ttZ_cHtp5
=== INFO::EFTProcessor::PrintValuesMap: ------------------------------------------------------------------------~
```

The outputs of this run can be found in `test/inputs/EFT/EFTRExFitter_Tutorial_EFT_ttWjttZcHt/`.

The plotting of yields and fitting of the EFT parametrisation step is
the same as before, but now includes the extra $t\bar{t}Z$ signal sample.
This gives plots like the following which are in the `EFT/` folder:


| Region | $t\bar{t}Wj_{EW}$ | $t\bar{t}Z$ |
|--------|--------|--------|
| $t\bar{t}Wj_{EW}$ SR |![ttWjEW SR](img/EFT/EFTRExFitter_Tutorial_EFT_ttWjttZcHt/EFT/Fits_SR_lep_pt_0_ttW_EW_cHt.png)  |![ttZ SR](img/EFT/EFTRExFitter_Tutorial_EFT_ttWjttZcHt/EFT/Fits_SR_lep_pt_0_ttZ_cHt.png) |
| $t\bar{t}Z$ CR |![ttWjEW CR](img/EFT/EFTRExFitter_Tutorial_EFT_ttWjttZcHt/EFT/Fits_CR3lttZ_ttW_EW_cHt.png)  |![ttZ CR](img/EFT/EFTRExFitter_Tutorial_EFT_ttWjttZcHt/EFT/Fits_CR3lttZ_ttZ_cHt.png) |

!!! warning
    It's important to check your parametrisation fits! In the above plots is an example of a parametrisation that has gone wrong due to the very large statistical uncertainty for the EFT samples in one of the bins. In this case, it's the highest bin of the $t\bar{t}Z$ CR for the $t\bar{t}Wj_{EW}$ signal (where the expected yield is very low).

Then you now also have the file `OUTPUTS_EFT/EFTRExFitter_Tutorial_EFT_ttWjttZcHt/EFT/EFT_Fit_results_ttZ.txt` containing the parametrisation coefficients:
```
NORMFACTORS
Expression_muEFT_ttZ_SR_lep_pt_0_bin0  1  0.0668706  0.00410467
Expression_muEFT_ttZ_SR_lep_pt_0_bin1  1  0.0697976  0.00438356
Expression_muEFT_ttZ_SR_lep_pt_0_bin2  1  0.0715314  0.00469313
Expression_muEFT_ttZ_SR_lep_pt_0_bin3  1  0.0694261  0.00479911
...
```

!!! example "Exercise"
    What do you notice about the EFT dependance for $t\bar{t}Z$ compared to $t\bar{t}Wj_{EW}$?

??? success "Solution"
    The depenence on the $t\bar{t}Z$ cross section from $c_{Ht}$ variations is predominantly linear, whereas before for $t\bar{t}Wj_{EW}$ the quadratic term dominated.

One can again visualise these effects with `EFTViz` where for the sake of time we will skip running the code but you would now see
there is now an additional $t\bar{t}Z$ row:

| Absolute yield change `2D_dabs_yield_quadratic_EFT_process_eftlims.png` | S/sqrt(B) of EFT signal `2D_dabspull_yield_quadratic_EFT_process_eftlims.png` |
|--------|--------|
|![Absolute EFT yield change](img/EFT/EFTRExFitter_Tutorial_EFT_ttWjttZcHt/EFT/EFTViz/2D_dabs_yield_quadratic_EFT_process_eftlims.png) | ![Significance of EFTsignal](img/EFT/EFTRExFitter_Tutorial_EFT_ttWjttZcHt/EFT/EFTViz/2D_dabspull_yield_quadratic_EFT_process_eftlims.png)|

Now we are again ready to actually run the fit. This is done in the
same way as before, just with the new config file:

```{ .bash .copy}
trex-fitter wdf config/EFTRExFitter_Tutorial_EFT_ttWjttZcHt.config
```

The following table shows the main results of this fit (outputs again in `test/inputs/EFT/EFTRExFitter_Tutorial_EFT_ttWjttZcHt/`):

!!! example "Exercise"
    What are the main observations you make from this fit compared to the $t\bar{t}Wj_{EW}$-only one?


| Fit type | Regions | NF & EFT Results |
|--------|--------|--------|
|$t\bar{t}Wj_{EW}$ only|![ttWjEW SR](img/EFT/EFTRExFitter_Tutorial_EFT_ttWjcHt/Plots/SR_lep_pt_0.png) | ![ttWjEW NFs](img/EFT/EFTRExFitter_Tutorial_EFT_ttWjcHt/NormFactors.png) ![ttWjEW EFTs](img/EFT/EFTRExFitter_Tutorial_EFT_ttWjcHt/EFTParams.png) ![ttWjEW-only Likelihood scan](img/EFT/EFTRExFitter_Tutorial_EFT_ttWjcHt/LHoodPlots/NLLscan_cHt.png)|
|$t\bar{t}Wj_{EW}$+$t\bar{t}Z$|![ttWjEW SR](img/EFT/EFTRExFitter_Tutorial_EFT_ttWjttZcHt/Plots/SR_lep_pt_0.png) ![ttZ CR](img/EFT/EFTRExFitter_Tutorial_EFT_ttWjttZcHt/Plots/CR3lttZ.png) | ![ttWjEW+ttZ NFs](img/EFT/EFTRExFitter_Tutorial_EFT_ttWjttZcHt/NormFactors.png) ![ttWjEW EFTs](img/EFT/EFTRExFitter_Tutorial_EFT_ttWjttZcHt/EFTParams.png) ![ttWjEW+ttZ Likelihood scan](img/EFT/EFTRExFitter_Tutorial_EFT_ttWjttZcHt/LHoodPlots/NLLscan_cHt.png)||

??? success "Solution"
    It can be seen that the $t\bar{t}Z$ CR now becomes effectively a SR as $t\bar{t}Z$ becomes a "signal"
    process. Note that there is no longer a $t\bar{t}Z$ NormFactor in this fit,
    all changes to $t\bar{t}Z$ are now absorbed by the EFT WC instead. The
    sensitivity to $c_{Ht}$ from $t\bar{t}Z$ is very large so the uncertainty goes down
    significantly (from ±4.7 with $t\bar{t}Wj_{EW}$ alone to +1.8/-1.9 with the
    addition of $t\bar{t}Z$). This is also reflected in the shape of the
    likelihood scan.


Now we move to the next fit which again jumps in complexity...



### 2 processes 2 EFT operators

In this setup we add the $O_{HQ}^{(1)}$ EFT operator, with WC $c_{HQ}^{(1)}$ (`cHQ1`), to the fit on top of
$c_{Ht}$. Both $t\bar{t}Wj_{EW}$ and $t\bar{t}Z$ processes are sensitive to both
operators. However, considering $t\bar{t}Z$ alone it's very hard to separate
the two as they are strongly correlated. The addition of the
sensitivity (and the different, quadratic, nature of the EFT impact)
from $t\bar{t}Wj_{EW}$ allows to begin to resolve this blind direction in the
fit.

The EFT dependence can again be extracted by running the `e` step for this config:
```{ .bash .copy}
trex-fitter e config/EFTRExFitter_Tutorial_EFT_ttWjttZcHtcHQ1.config
```

The outputs are as usual in the corresponding folder: `test/inputs/EFT/EFTRExFitter_Tutorial_EFT_ttWjttZcHtcHQ1/`.


!!! example "Exercise"
    What do you now notice about the EFT parametrisation function?

??? success "Solution"
    You can observe that the function `f(x[])` is now 2-dimensional (`x[0]=cHt` and `x[1]=cHQ1`)
    TODO: Missing cross terms?

    ```
    Processing EFT inputs and fitting to get parametrisation...
    === INFO::EFTProcessor::PrintCoeffMap: ------------------------------------------------------------------------
    === INFO::EFTProcessor::PrintCoeffMap: f(x[]) = [0] + [1]*x[0] + [2]*x[0]*x[0] + [3]*x[1] + [4]*x[1]*x[1]
    === INFO::EFTProcessor::PrintCoeffMap:
    === INFO::EFTProcessor::PrintCoeffMap: x[0] : cHt
    === INFO::EFTProcessor::PrintCoeffMap: x[1] : cHQ1
    === INFO::EFTProcessor::PrintCoeffMap:
    === INFO::EFTProcessor::PrintCoeffMap: [0] = 0
    === INFO::EFTProcessor::PrintCoeffMap: [1] coefficient for:
    === INFO::EFTProcessor::PrintCoeffMap:       cHt^1
    === INFO::EFTProcessor::PrintCoeffMap: [2] coefficient for:
    === INFO::EFTProcessor::PrintCoeffMap:       cHt^2
    === INFO::EFTProcessor::PrintCoeffMap: [3] coefficient for:
    === INFO::EFTProcessor::PrintCoeffMap:       cHQ1^1
    === INFO::EFTProcessor::PrintCoeffMap: [4] coefficient for:
    === INFO::EFTProcessor::PrintCoeffMap:       cHQ1^2
    === INFO::EFTProcessor::PrintCoeffMap: ------------------------------------------------------------------------
    === INFO::EFTProcessor::PrintValuesMap: ------------------------------------------------------------------------
    === INFO::EFTProcessor::PrintValuesMap: Parameters  : x[0]      x[1]
    === INFO::EFTProcessor::PrintValuesMap: Coefficients: cHt       cHQ1
    === INFO::EFTProcessor::PrintValuesMap: Parameter   : -5.000000 0.000000        EFT_ttW_EW_cHtm5
    === INFO::EFTProcessor::PrintValuesMap: Parameter   : -2.000000 0.000000        EFT_ttW_EW_cHtm2
    === INFO::EFTProcessor::PrintValuesMap: Parameter   : -1.000000 0.000000        EFT_ttW_EW_cHtm1
    === INFO::EFTProcessor::PrintValuesMap: Parameter   : 1.000000  0.000000        EFT_ttW_EW_cHtp1
    === INFO::EFTProcessor::PrintValuesMap: Parameter   : 2.000000  0.000000        EFT_ttW_EW_cHtp2
    === INFO::EFTProcessor::PrintValuesMap: Parameter   : 5.000000  0.000000        EFT_ttW_EW_cHtp5
    === INFO::EFTProcessor::PrintValuesMap: Parameter   : 0.000000  -5.000000       EFT_ttW_EW_cHQ1m5
    === INFO::EFTProcessor::PrintValuesMap: Parameter   : 0.000000  -2.000000       EFT_ttW_EW_cHQ1m2
    === INFO::EFTProcessor::PrintValuesMap: Parameter   : 0.000000  -1.000000       EFT_ttW_EW_cHQ1m1
    === INFO::EFTProcessor::PrintValuesMap: Parameter   : 0.000000  1.000000        EFT_ttW_EW_cHQ1p1
    === INFO::EFTProcessor::PrintValuesMap: Parameter   : 0.000000  2.000000        EFT_ttW_EW_cHQ1p2
    === INFO::EFTProcessor::PrintValuesMap: Parameter   : 0.000000  5.000000        EFT_ttW_EW_cHQ1p5
    === INFO::EFTProcessor::PrintValuesMap: ------------------------------------------------------------------------

    ```

    

The plotting of yields and fitting of the EFT parametrisation step is
the same as before, but now includes addtional plots for the $c_{HQ}^{(1)}$ parametrisations:

| Operator | Region | $t\bar{t}Wj_{EW}$ | $t\bar{t}Z$ |
|--------|--------|--------|--------|
| **$c_{Ht}$** | $t\bar{t}Wj_{EW}$ SR |![ttWjEW SR](img/EFT/EFTRExFitter_Tutorial_EFT_ttWjttZcHtcHQ1/EFT/Fits_SR_lep_pt_0_ttW_EW_cHt.png)  |![ttZ SR](img/EFT/EFTRExFitter_Tutorial_EFT_ttWjttZcHtcHQ1/EFT/Fits_SR_lep_pt_0_ttZ_cHt.png) |
| **$c_{Ht}$** | $t\bar{t}Z$ CR |![ttWjEW CR](img/EFT/EFTRExFitter_Tutorial_EFT_ttWjttZcHtcHQ1/EFT/Fits_CR3lttZ_ttW_EW_cHt.png)  |![ttZ CR](img/EFT/EFTRExFitter_Tutorial_EFT_ttWjttZcHtcHQ1/EFT/Fits_CR3lttZ_ttZ_cHt.png) |
| **$c_{HQ}^{(1)}$** | $t\bar{t}Wj_{EW}$ SR |![ttWjEW SR](img/EFT/EFTRExFitter_Tutorial_EFT_ttWjttZcHtcHQ1/EFT/Fits_SR_lep_pt_0_ttW_EW_cHQ1.png)  |![ttZ SR](img/EFT/EFTRExFitter_Tutorial_EFT_ttWjttZcHtcHQ1/EFT/Fits_SR_lep_pt_0_ttZ_cHQ1.png) |
| **$c_{HQ}^{(1)}$** | $t\bar{t}Z$ CR |![ttWjEW CR](img/EFT/EFTRExFitter_Tutorial_EFT_ttWjttZcHtcHQ1/EFT/Fits_CR3lttZ_ttW_EW_cHQ1.png)  |![ttZ CR](img/EFT/EFTRExFitter_Tutorial_EFT_ttWjttZcHtcHQ1/EFT/Fits_CR3lttZ_ttZ_cHQ1.png) |

!!! note
    Note in the above there are greyed out data points in the plots. These
    represent the data points for WCs that are not the one being
    shown. E.g. in the $c_{Ht}$ plots the $c_{HQ}^{(1)}$ points are greyed out and
    vice versa.

    Below you can see a visualisation of such a 2D parametrisation (not from this exact example):

    | Visualisation of 2D parametrisation |
    |------|
    |![2Dparam](img/EFT/2D_param.png)|


!!! example "Exercise"
    What do you notice about the difference in dependancy of $c_{Ht}$ and $c_{HQ}^{(1)}$ on the cross section?

??? success "Solution"
    For $t\bar{t}Z$ the have similar magnitude but different sign.

    For $t\bar{t}Wj_{EW}$ the linear terms also seem to have opposite sign but in both cases they're dominated by the quadratic term.


Again we can visualise these effects with the EFTViz tool:

| Absolute yield change | S/sqrt(B) of EFT signal |
|--------|--------|
|![Absolute EFT yield change](img/EFT/EFTRExFitter_Tutorial_EFT_ttWjttZcHtcHQ1/EFT/EFTViz/2D_dabs_yield_quadratic_EFT_process_eftlims.png) | ![Significance of EFTsignal](img/EFT/EFTRExFitter_Tutorial_EFT_ttWjttZcHtcHQ1/EFT/EFTViz/2D_dabspull_yield_quadratic_EFT_process_eftlims.png)|
|![Absolute EFT yield change](img/EFT/EFTRExFitter_Tutorial_EFT_ttWjttZcHtcHQ1/EFT/EFTViz/2D_dabs_yield_quadratic_process_EFT_eftlims.png) | ![Significance of EFTsignal](img/EFT/EFTRExFitter_Tutorial_EFT_ttWjttZcHtcHQ1/EFT/EFTViz/2D_dabspull_yield_quadratic_process_EFT_eftlims.png)|

| S/sqrt(B) of EFT combined by process | S/sqrt(B) of EFT combined EFT effect |
|--------|--------|
|![Absolute EFT yield change](img/EFT/EFTRExFitter_Tutorial_EFT_ttWjttZcHtcHQ1/EFT/EFTViz/dabspull_quadratic_EFT_process.png) | ![Significance of EFTsignal](img/EFT/EFTRExFitter_Tutorial_EFT_ttWjttZcHtcHQ1/EFT/EFTViz/dabspull_quadratic_process_EFT.png)|



Now we're ready to run the fit again! As usual the command to execute
is the following with the new config file:

```{ .bash .copy}
trex-fitter wdf config/EFTRExFitter_Tutorial_EFT_ttWjttZcHt.config
```

The fit results (found in
`test/inputs/EFT/EFTRExFitter_Tutorial_EFT_ttWjttZcHtcHQ1/`) are
summarised in the table below. One can see the new sensitivity to
$c_{HQ}^{(1)}$, however it can also immediately be see that the
sensitivity to $c_{Ht}$ gets worse with this fit configuration. This
is because of the high correlation between $c_{Ht}$ and
$c_{HQ}^{(1)}$.

| Fit type | $c_{Ht}$ | $c_{Ht}$+$c_{HQ}^{(1)}$ |
|--------|--------|--------|
| EFT Results | ![ttWjEW EFTs](img/EFT/EFTRExFitter_Tutorial_EFT_ttWjttZcHt/EFTParams.png) ![cHt corr matrix](img/EFT/EFTRExFitter_Tutorial_EFT_ttWjttZcHt/CorrMatrix.png) | ![ttWjEW EFTs](img/EFT/EFTRExFitter_Tutorial_EFT_ttWjttZcHtcHQ1/EFTParams.png) ![ttWjEW EFTs](img/EFT/EFTRExFitter_Tutorial_EFT_ttWjttZcHtcHQ1/CorrMatrix.png)|
| 1D Likelihood Scans | ![ttWjEW-only Likelihood scan](img/EFT/EFTRExFitter_Tutorial_EFT_ttWjcHt/LHoodPlots/NLLscan_cHt.png) | ![cHt NLL scan](img/EFT/EFTRExFitter_Tutorial_EFT_ttWjttZcHtcHQ1/LHoodPlots/NLLscan_cHt.png) ![cHQ1 NLL scan](img/EFT/EFTRExFitter_Tutorial_EFT_ttWjttZcHtcHQ1/LHoodPlots/NLLscan_cHQ1.png) |


However, there is some good news... Before finishing this example it's
interesting to consider the results of two similar fit setups, but
where there is only one process in each, but still two EFT
operators. The 2D likelihood scans, as a function of $c_{Ht}$ vs
$c_{HQ}^{(1)}$, below show that the results for these two setups give
complementary information. For $t\bar{t}Z$-only there is a blind
direction in the fit because $c_{Ht}$ vs $c_{HQ}^{(1)}$ are highly
degenerate, and as already seend the sensitivity of $t\bar{t}Wj_{EW}$
in absolute terms is weaker than for $t\bar{t}Z$.

| $t\bar{t}Z$-only | $t\bar{t}Wj_{EW}$-only | 
|--------|--------|
|![ttZ](img/EFT/EFTRExFitter_Tutorial_EFT_ttZcHtcHQ1/LHoodPlots/NLLscan_cHt_cHQ1.png)|![ttWjEW](img/EFT/EFTRExFitter_Tutorial_EFT_ttWjcHtcHQ1/LHoodPlots/NLLscan_cHt_cHQ1.png)|

However, the 2D likelihood scan of the 2 process 2 operator fit is
shown below, it combines information from both processes and no longer
has a flat direction, it is limited at large values by the quadratic
nature of the $t\bar{t}Wj_{EW}$ EFT dependence and limits the possible
range of values:

| $t\bar{t}Z$+$t\bar{t}Wj_{EW}$ 2D Likelihood Scan `LHoodPlots/NLLscan_cHt_cHQ1.png` |
|--------|
|![2D Likelihood scan](img/EFT/EFTRExFitter_Tutorial_EFT_ttWjttZcHtcHQ1/LHoodPlots/NLLscan_cHt_cHQ1.png)|

This example hopefully helps to explain the basics of an EFT fit, how
to put it together with `EFTRExFitter` and give some phenomenological
insight into why multi-process multi-operator fits can be challenging
but also important!

</br>
!!! info 
    <h2> :rotating_light: **This is the end of our adventure. Hopefully it has helped to advertise
    and explain the main features of `EFTRExFitter`!** :rotating_light: </h2>

    If you got this far and still have time left feel free to go onto the bonus examples below!
    
</br></br>

### Adding EFT cross-terms

We have already included single-operator pure EFT terms,
e.g. $c_{Ht}^2$. These enter the EFT lagrangian at order $\Lambda^4$,
but there are other EFT terms that enter at this order: the
cross-terms including pairs of operators, e.g. $c_{Ht}c_{HQ}^{(1)}$. The can be included in `EFTRExFitter` in quite a straightforward way using the same syntax as before.

!!! example "Exercise"
    Can you guess the correct syntax to introduce the EFT samples containing these cross-terms?
    For $t\bar{t}Wj_{EW}$ the corresponding samples would need to use the information, below try writing the `Sample` blocks for these:

    - `EFT_ttW_EW_cHQ1_m0p3_cHt_m0p3`: `cHQ1=-0.3,cHt=-0.3`: `mc_generator_weights[178]`
    - `EFT_ttW_EW_cHQ1_p0p4_cHt_p0p4`: `cHQ1=0.4,cHt=0.4`: `mc_generator_weights[180]`
  
 
??? success "Solution"
    Once you are done they should look like this:
    ```yaml
    Sample: "EFT_ttW_EW_cHQ1_m0p3_cHt_m0p3"
      Type: EFT
      MultiplyBy: "ttW_EW_NLO_GHOST"
      DivideBy: "ttW_EW_LO_GHOST"
      EFTSMReference: "ttW_EW"
      EFTTitle: "cHQ1=c_{HQ}^{1},cHt=c_{Ht}"
      EFTParam: "cHQ1*cHt"
      EFTValue: "cHQ1=-0.3,cHt=-0.3"
      NtupleFiles: "EFT/516250d","EFT/516250a","EFT/516250e"
      MCweight: "weight_nominal*mc_generator_weights[178]/mc_generator_weights[0]"
    
    Sample: "EFT_ttW_EW_cHQ1_p0p4_cHt_p0p4";
      Type: EFT
      MultiplyBy: "ttW_EW_NLO_GHOST"
      DivideBy: "ttW_EW_LO_GHOST"
      EFTSMReference: "ttW_EW"
      EFTTitle: "cHQ1=c_{HQ}^{1},cHt=c_{Ht}"
      EFTParam: "cHQ1*cHt"
      EFTValue: "cHQ1=0.4,cHt=0.4"
      NtupleFiles: "EFT/516250d","EFT/516250a","EFT/516250e"
      MCweight: "weight_nominal*mc_generator_weights[180]/mc_generator_weights[0]";
    ```
    
When you run you should see:
```
Processing EFT inputs and fitting to get parametrisation...
=== INFO::EFTProcessor::PrintCoeffMap: ------------------------------------------------------------------------
=== INFO::EFTProcessor::PrintCoeffMap: f(x[]) = [0] + [1]*x[0] + [2]*x[0]*x[0] + [3]*x[1] + [4]*x[1]*x[1] + [5]*x[0]*x[1]
=== INFO::EFTProcessor::PrintCoeffMap:
=== INFO::EFTProcessor::PrintCoeffMap: x[0] : cHt
=== INFO::EFTProcessor::PrintCoeffMap: x[1] : cHQ1
=== INFO::EFTProcessor::PrintCoeffMap:
=== INFO::EFTProcessor::PrintCoeffMap: [0] = 0
=== INFO::EFTProcessor::PrintCoeffMap: [1] coefficient for:
=== INFO::EFTProcessor::PrintCoeffMap:       cHt^1
=== INFO::EFTProcessor::PrintCoeffMap: [2] coefficient for:
=== INFO::EFTProcessor::PrintCoeffMap:       cHt^2
=== INFO::EFTProcessor::PrintCoeffMap: [3] coefficient for:
=== INFO::EFTProcessor::PrintCoeffMap:       cHQ1^1
=== INFO::EFTProcessor::PrintCoeffMap: [4] coefficient for:
=== INFO::EFTProcessor::PrintCoeffMap:       cHQ1^2
=== INFO::EFTProcessor::PrintCoeffMap: [5] coefficient for:
=== INFO::EFTProcessor::PrintCoeffMap:       cHt^1
=== INFO::EFTProcessor::PrintCoeffMap:       cHQ1^1
=== INFO::EFTProcessor::PrintCoeffMap: ------------------------------------------------------------------------
=== INFO::EFTProcessor::PrintValuesMap: ------------------------------------------------------------------------
=== INFO::EFTProcessor::PrintValuesMap: Parameters  : x[0]	x[1]
=== INFO::EFTProcessor::PrintValuesMap: Coefficients: cHt	cHQ1
=== INFO::EFTProcessor::PrintValuesMap: Parameter   : -5.000000	0.000000	EFT_ttW_EW_cHtm5
=== INFO::EFTProcessor::PrintValuesMap: Parameter   : -2.000000	0.000000	EFT_ttW_EW_cHtm2
=== INFO::EFTProcessor::PrintValuesMap: Parameter   : -1.000000	0.000000	EFT_ttW_EW_cHtm1
=== INFO::EFTProcessor::PrintValuesMap: Parameter   : 1.000000	0.000000	EFT_ttW_EW_cHtp1
=== INFO::EFTProcessor::PrintValuesMap: Parameter   : 2.000000	0.000000	EFT_ttW_EW_cHtp2
=== INFO::EFTProcessor::PrintValuesMap: Parameter   : 5.000000	0.000000	EFT_ttW_EW_cHtp5
=== INFO::EFTProcessor::PrintValuesMap: Parameter   : 0.000000	-5.000000	EFT_ttW_EW_cHQ1m5
=== INFO::EFTProcessor::PrintValuesMap: Parameter   : 0.000000	-2.000000	EFT_ttW_EW_cHQ1m2
=== INFO::EFTProcessor::PrintValuesMap: Parameter   : 0.000000	-1.000000	EFT_ttW_EW_cHQ1m1
=== INFO::EFTProcessor::PrintValuesMap: Parameter   : 0.000000	1.000000	EFT_ttW_EW_cHQ1p1
=== INFO::EFTProcessor::PrintValuesMap: Parameter   : 0.000000	2.000000	EFT_ttW_EW_cHQ1p2
=== INFO::EFTProcessor::PrintValuesMap: Parameter   : 0.000000	5.000000	EFT_ttW_EW_cHQ1p5
=== INFO::EFTProcessor::PrintValuesMap: Parameter   : -0.300000	-0.300000	EFT_ttW_EW_cHQ1_m0p3_cHt_m0p3
=== INFO::EFTProcessor::PrintValuesMap: Parameter   : 0.400000	0.400000	EFT_ttW_EW_cHQ1_p0p4_cHt_p0p4
=== INFO::EFTProcessor::PrintValuesMap: ------------------------------------------------------------------------
```

!!! note
    You can see that the functional form of the parametrisation now differs from the previous two operator examples due to the addition of this new cross-term: ` [5]*x[0]*x[1]`.

An example config for this kind of setup can be seen in `config/EFTRExFitter_Tutorial_EFT_ttWjttZcHtcHQ1_CrossTerms.config`.

You can see the parametrisations with and without the cross-term below:

| Parametrisations w/o cross-term | Parametrisations w/ cross-term |
|--------|--------|
|![parametrisation](img/EFT/EFTRExFitter_Tutorial_EFT_ttWjttZcHtcHQ1/EFT/Fits_SR_lep_pt_0_ttW_EW_cHt.png)|![parametrisation cross-term](img/EFT/EFTRExFitter_Tutorial_EFT_ttWjttZcHtcHQ1_CrossTerms/EFT/Fits_SR_lep_pt_0_ttW_EW_cHt.png)|

!!! note
    Note the two additional grey points that do not have $c_{Ht}=0$; these are the cross-term points. (They are a bit hard to spot!)


### Performing a linear-term-only EFT fit

Everything shown so far includes both linear and quadratic EFT
contributions. There are many reasons why it's important to have the
ability to consider only the impact of linear EFT effects (one common
reason is concerns about the EFT region of validity). One way to
achieve this is to input EFT samples that only include the linear
term, but in practise very often samples include both terms. Therefore
a straightforward method to make the parameterisations using both
terms but then only include the linear terms in the fit has been
implemented in `TRExFitter`.  The following shows how this is done
with the `EFTOrder` parameter in the `Fit` block:

<table border="0" >
<tr>
<th>Before - Linear+Quadratic</th>
<th>After - Linear-only</th>
</tr>
<tr>
<td>

```{ .yaml .copy}
Fit: "fit"
  FitType: EFT
  EFTOrder: ALL
  ...
```

</td>
<td>

```{ .yaml .copy}
Fit: "fit"
  FitType: EFT
  EFTOrder: LINEAR
  ...
```

</td>
 </tr>
</table>

You can find an example config for this setup here: `config/EFTRExFitter_Tutorial_EFTLinear_ttWjttZcHtcHQ1.config`.

Below you can see the impact on the fit results:

| Linear and Quadratic  | Linear-only  |
|--------|--------|
|![linquad](img/EFT/EFTRExFitter_Tutorial_EFT_ttWjttZcHtcHQ1/EFTParams.png) |![lin](img/EFT/EFTRExFitter_Tutorial_EFTLinear_ttWjttZcHtcHQ1/EFTParams.png)|

In this example the quadratic terms, especially in $t\bar{t}Wj_{EW}$, are very important.

!!! note
    There is currently an issue in `EFTRExFitter` that means the `w` step has to be executed twice when running the `EFTOrder: LINEAR` option, but the following should work:
    ```
    trex-fitter ew config/EFTRExFitter_Tutorial_EFTLinear_ttWjttZcHtcHQ1.config
    trex-fitter wf config/EFTRExFitter_Tutorial_EFTLinear_ttWjttZcHtcHQ1.config
    ```

</br></br>

## Common mistakes and known issues with EFTRExFitter

There are a few features of `EFTRExFitter` which require users to be a
bit careful, and/or take into consideration issues not generally
present in more traditional signal strength fits. In addition there
are few known issues that we are still working on improving. A list of
these kinds of issues are highlighted below.


### One-sided rankings

In EFT fits where there is a strong quadratic dependence on the cross
section for some operators (like $t\bar{t}Wj_{EW}$) this can lead to
unusual behaviour in the ranking plots. In particular very asymmetric
ranking plots are common. This is expected, and it's a direct result
of the quadratic dependence on the WC, as opposed to the usual linear
dependence that is more standard in e.g. a signal strenght fit.

This is the sort of behaviour that can be seen:

| Linear and Quadratic  | Linear-only  |
|--------|--------|
|![ranking linquad](img/EFT/Ranking_LinQuad.png) | ![ranking lin-only](img/EFT/Ranking_LinearOnly.png)|

The ranking in this case is not technically wrong, and there are a
couple of approaches to deal with this, that are still under
discussion. One is to simply take the large variation for each
nuisance parameter (which is expected to be correct) and
symmetrise. Another option is to quantify the effect on the 68%
confidence interval for each NP variation and quote this value.


### Only works with ntuple inputs

The current implementation of `EFTRExFitter` only works using the `ReadFrom: NTUP` run mode. We plan to soon also make the `ReadFrom: HIST` available!


### Zero SM (BSM-only couplings)

Currently `EFTRExFitter` works by multplying the yeild of each EFT signal process by a dedicated scale factor for each bin in the analysis. In this construction the SM is defined as SF=1. However, this does not easily accomodate situations where ther is no signal process in the SM and the signal only comes in through the EFT operator. There is a workaround for this developed by the 3-tops analysis. You can see a discussion of it in this [talk](https://indico.cern.ch/event/1395887/#10-topq-2021-14-search-for-sam).


### Systematics on signal 

The way the EFT parametrisations are applied currently involves
slitting samples up into one `Sample` per region bin. A consequence of
this is that the systematics on the signal also get applied for each
of these per-bin samples. As a results it's possible that the usual
pruning procedure does not perform as expected. You can see an example of this in the following figure:

| Pruning |
|--------|
|![pruning](img/EFT/Pruning.png) |

The repeated `ttW_EW` and `ttZ` samples are a result of the per-bin sample split.


### Bad parametrisations

There is currently no automated check in `EFTRExFitter` that the
parametrisation fits have good quality. This should be checked at
least by eye by analysers.


### EFT Correlations

There is currenly a bug in the EFT correlation matrix creation
(`EFT_CorrMatrix.png`) so this should be ignored. The normal
correlation matrix (`CorrMatrix.png`) is still correct so this can
safely be used instead.


### Issue with linear-only fit workspace creation

There is currently an issue in `EFTRExFitter` that means the `w` step
has to be executed twice when running the `EFTOrder: LINEAR` option,
but the following should work:

```
trex-fitter ew config/EFTRExFitter_Tutorial_EFTLinear_ttWjttZcHtcHQ1.config
trex-fitter wf config/EFTRExFitter_Tutorial_EFTLinear_ttWjttZcHtcHQ1.config
```
