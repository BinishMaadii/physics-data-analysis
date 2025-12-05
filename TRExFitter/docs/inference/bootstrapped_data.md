# Bootstrapped data

In several cases, it is important to run a fit on bootstrapped data.
This is pseudo-data generated applying a random Poisson number for each data event, usually based on run number and event number as seeds for the random number generator.
If the random numbers are generated consistently between different measurements, this technique allows to evaluate the statistical correlations between measurements.
Additionally, the spread of the fitted values to the replicas can be used to cross-check the estimate of the statistical uncertainty.

However, this requires passing many histograms as an input to the fit (usually thousands), thus the standard TRExFitter per-sample configuration is not very efficient.
Instead, a more convenient setup to pass the histogram (in case of histogram inputs) is provided.

## Setting bootstrap data histograms in the config file

A new Sample type, `BOOTSTRAPDATA`, is provided and should be used when passing the bootstrapped data.
All the usual settings for the file/histogram paths work in the usual way, but it is required that exactly one of the options that set the histogram location contains the substring`BOOTSTRAPPLACEHOLDER` in the part of the path to the histogram specifying the unique replica identifier in the file name or file path or histogram suffix.
You will later specify what that identifier is so that it is used to replace BOOTSTRAPPLACEHOLDER.
Then, a new config option `BootstrapReplicasPlaceholderReplacement` is provided.
This option takes three arguments, separated with a comma.
The first argument is a string that will be used to replace the `BOOTSTRAPPLACEHOLDER` place holder and the string will be appended by the string version of the numbers ranging from the second up to the third argument.
In this way, any number of histograms can be added.
As an example, have a look at the configuration below:

```
Sample: "Replicas"
  Title: "Replicas"
  Type: BOOTSTRAPDATA
  HistoPath: ./
  HistoFile: "bootstraps"
  HistoNameSuffs: BOOTSTRAPPLACEHOLDER
  BootstrapReplicasPlaceholderReplacement: _replica_,0,9
```

In this example, histograms will be read from file "boostraps.root" and the histogram path will use `HistoNameSuffs` as `_replica_0`, `_replica_1`, `_replica_2`, ... `_replica_9`.
The placeholder can be put in any of the path setting options e.g. the following configuration block:

```
Sample: "Replicas"
  Title: "Replicas"
  Type: BOOTSTRAPDATA
  HistoPath: ./
  HistoFile: "Bootstrap_BOOTSTRAPPLACEHOLDER"
  BootstrapReplicasPlaceholderReplacement: file_,0,9
```

Will look for files called `Bootstrap_file_0.root`, ... `Bootstrap_file_9.root`.

## Running the fit on the bootstrap replicas

Once the histograms are read during the `h` step, the standard `w` step should be run.
Running the `f` step will behave as before, but if Fit block option `FitBootstrappedData` is set to `TRUE` (can be set via command line), after the standard fit the code will fix all NPs to their fitted values and run stat-only fits on all bootstrap replicas.
The results will be stored in a ROOT file `bootstraps.root` in the `Fits` folder.
The file will contain a TTree where each event represents one bootstrap replica and each fitted NormFactor value will be stored as a branch with the name of the NormFactor.  
The `FitBootstrappedData` option can also be used as a command line option.

