# Bootstrapping to test robustness

In many cases, the lack of a large MC dataset for a given sample can lead to a large statistical uncertainty entering the fit.
If the sample is not entering the fit as a part of the nominal prediction, but instead as an alternative sample for one or more systematics, the fit has no way of evaluating the impact of a large statistical uncertainty (e.g. no `Gammas`).
This is where bootstrapping becomes useful. Bootstrapping is the process of generating N replicas of a given dataset, such that each replica is derived by introducing a Poisson flucutation according to the statistical uncertainty in the dataset.
The replica datasets can be used to evaluate the corresponding distribution of measurements.
The various applications of bootstrapping can be found [here](https://cds.cern.ch/record/2759945/files/ATL-PHYS-PUB-2021-011.pdf).

TRExFitter provides a simple bootstrapping interface to allow the above studies to be performed easily.
The way replicas are created in TRExFitter is by drawing a unique weight for each event from a Poisson distribution with a rate $\lambda = 1$.
You can implement your own method to drawing weights (just change the example config settings below to reflect that).


## How to set up your config for bootstrapping

*You are advised to create a new configuration file with new histograms and output folders before you start bootstrapping*

The components needed for a complete bootstrapping config are:

- A function defining the distribution to draw weights from. A default function is provided in `util/BootstrapDefault.C`.
- NTuples with the branches `eventNumber` and `mcChannelNumber` (name is un-important)
- The following job options:
    - `CustomFunctions`: Path to `.cc` file containing function for weight drawing
    - `Bootstrap`: Name of function for weight drawing and expected arguments
    - One of:
        - `BootstrapSyst`: Name of Systematic being bootstrapped
        - `BootstrapSample`: Name of Sample being bootstrapped
    - (Optional) `BootstrapNomHistos`: Path to histograms folder containing non-bootstrapped samples and systematics histograms

To bootstrap a systematic `MySyst` using the default method, you should add the following lines to your `Job` block:

```
CustomFunctions: "util/BootstrapDefault.cc"
Bootstrap: BootstrapDefault(eventNumber+mcChannelNumber+BootstrapIdx)
BootstrapSyst: MySyst
```

And similary to bootstrap a sample `MySample`, replace `BootstrapSyst: MySyst` with `BootstrapSample: MySample`.
If you want to specify systematics that are correlated to a nominal sample that is being bootstrapped, you should add `IsCorrelated: TRUE` to
the `Systematic` blocks for such systematics.


When you are running a bootstrapping measurment/replica, you will provide `BootstrapIdx` in the command line using `BootstrapIdx=<i>` to produce/use
the `i`th replica.

If runing the `n` step for your entire model takes a really long time, you are advised to just run the `n`-step for the relevant histogram to be bootstrapped by
specifying the appropriate settings in command line, then specify the path to your nominal histograms using

```
BootstrapNomHistos: /Path/To/Nominal/Histograms/
```

which allows TRExFitter to look for histograms of non-bootstrapped histograms in another directory to the default one.

## How to produce and use bootstrapping replicas

To produce the `i`th replica of a dataset, run:

```
trex-fitter n myconfig.config BootstrapIdx=i
```

then to run a fit using that replica, use:

```
trex-fitter wf myconfig.config BootstrapIdx=i
```

## What to expect from bootstrapping

For the following config setup:

```
CustomFunctions: "util/BootstrapDefault.cc"
Bootstrap: BootstrapDefault(eventNumber+mcChannelNumber+BootstrapIdx)
BootstrapSyst: MySyst
```

After running:

```
trex-fitter n myconfig.config BootstrapIdx=0
```

You should find the following histogram
```
MyFit/Histograms/MyFit_histos_MySyst_0.root
```

or the equivalent files if you split your histograms by region.
This will contain all your histograms as they always were, except the `MySyst` histogram which should be a replica.
You should have a similar result if you are bootstrapping a sample.

If you do this $N$ times, you will have $N$ histogram files, which you should be able to visualise by plotting a similar plot to the following:

![bootstrappedSyst](img/bootstrap_visualise_syst.png)

Now, if you run a fit using a replica with

```
trex-fitter wf myconfig.config BootstrapIdx=0
```

you should expect the fit results to be stored in

```
MyFit/fits/MySyst_BSId0/MyFit.txt
```

TRExFitter will *NOT* try to produce $N$ versions of the fit plots (e.g. pulls).
You can work around that by using a suffix for each replica fit.
You should also write your own code to visualise the distribution of the various fit results, depending on what you're interested in.