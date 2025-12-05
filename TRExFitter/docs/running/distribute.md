
# Distributing TRExFitter Jobs

There are often stages in the usage of `TRExFitter` that can take a long time to run due to the complexity of the fit models.
Commonly, these slow stages are

1. Histogram Reading (`n`-step)
2. Likelihood Scans (`x`-step, [see here](../inference/likelihood_scan.md) )
3. Ranking Plots (`r`-step, [see here](../inference/ranking.md))
4. Validation Plots Production
5. Bootstrapping ([see here](../model_studies/bootstrapping.md))

Luckily, the command-line interface of `TRExFitter` (see [this section](howto.md#command-line-options)) can be turned into a powerful tool to parallelise these tasks.
In this section there is some guidance on how to parallelise these tasks.

## The general principle and helpful utilities

The theme of all the example use-cases shown here is that we want to produce a list of `trex-fitter` jobs of the form

```
trex-fitter <step> <config> Option=<SetOption1>
trex-fitter <step> <config> Option=<SetOption2>
trex-fitter <step> <config> Option=<SetOption3>
```

then one can submit such list of jobs to some batch system, (e.g. `HTCondor`) or execute them locally in a parallel manner (e.g. background jobs).
Most of the work is in creating the job list.

There is no central utility included in `TRExFitter` to prepare the list, but users often write their own.
One such code with some degree of flexibility can be found in [this github repository](https://github.com/MoAly98/TRExSplitter), which is `config`-based and has some examples on how to use it for creating `n`/`r`/`x`-step job lists.


## Distributing N-tuple reading

The `Regions`, `Samples` and `Systematics` command line options can be used to build histograms only for specific combination of the 3 classes.
This is very useful for histogram production in the `n` step in `TRExFitter`.

### Splitting by regions only

If you will split by region, you should add the line:

```SplitHistoFiles: TRUE```

to the `Job` block of your configuration file.
This will automatically allow TRExFitter to anticipate histograms from each region to live in a separate `.root` file.

You can run one job per `Region` for example with:

```bash
trex-fitter n example.config Regions="Region1"
```
then running
```bash
trex-fitter n example.config Regions="Region2"
```
and so on..


### Splitting even more

It is possible to go step further and also split systematics and samples into different jobs.
This will involve a bit more work, since there is no configuration file option to tell `TRExFitter` to anticipate such splitting.
To get around this, you should use `SaveSuffix` in the command line to dump the output of each
job that targets a specific systematic/region/sample combination, into a separate file.

For example:

```
trex-fitter n example.config Systematics=Syst1:Regions=Region1:Samples=Sample1:SaveSuffix=_Syst1_Sample1
trex-fitter n example.config Systematics=Syst2:Regions=Region2:Samples=Sample2:SaveSuffix=_Syst2_Sample2
```

Note that here we did not specify the `Region` in the suffix, because we assume that the `SplitHistoFiles` option is enabled which takes care of creating one file
per region on its own.

### Merging with hupdate

Once you've ran `N`-jobs with your preferred splitting, you will need to combine all the individual job outputs into one file per region (if `SplitHistoFiles` is enabled).
For this, a macro `hupdate` is included, which mimics ROOT's `hadd` functionality, but without adding histograms if they have the same name.
Instead it only keeps one histogram (the first one) when it runs into duplicates.
This will be exactly what you need for making your inputs ready for further `TRExFitter` stages.
An example usage of this utility is demonstrated here:

```
trex-fitter n config/ttH2015.config Systematics=BTag_B_NP1:SaveSuffix=_BTag_B_NP1
trex-fitter n  config/ttH2015.config Exclude=BTag_B_NP1:SaveSuffix=_rest

hupdate.exe ttH2015/Histograms/ttH2015_HThad_4j2b_histos.root ttH2015/Histograms/ttH2015_HThad_4j2b_histos_rest.root ttH2015/Histograms ttH2015_HThad_4j2b_histos_BTag_B_NP1.root

hupdate.exe ttH2015/Histograms/ttH2015_HThad_5j3b_histos.root ttH2015/Histograms/ttH2015_HThad_5j3b_histos_rest.root ttH2015/Histograms/ttH2015_HThad_5j3b_histos_BTag_B_NP1.root

hupdate.exe ttH2015/Histograms/ttH2015_HThad_ge6jge4b_histos.root ttH2015/Histograms/ttH2015_HThad_ge6jge4b_histos_rest.root ttH2015/Histograms/ttH2015_HThad_ge6jge4b_histos_BTag_B_NP1.root

trex-fitter dwf config/ttH2015.config
```

## Distributing Likelihood Scans

### 1D Scans
The likelihood scan evaluates multiple points on a curve, which are completely independent steps and can be run separate jobs.
For example:
```
trex-fitter f <config> 'RunLHscan=FALSE'
trex-fitter x <config> 'LHscanStep=0'
trex-fitter x <config> 'LHscanStep=1'
trex-fitter x <config> 'LHscanStep=2'
...
```
Note that LHScanStep can be assigned values of $0  \leq x \leq N-1$, where N is the number of scan points the plot should have.

Once all jobs have completed, there will be `N`` output files each containing a single point on the likelihood scan curve.
Execute the following script to merge all N output files together and produce the final likelihood scan curve:

```
root -l 'TRExFitter/scripts/MergeLikelihoodScan.C("<config>")'
```

Note the use of single and double quotes, they are important.

### 2D Scans

The procedure to parallelise 2D scans is very similar.
All you need to add is a second command line option to specify the y-axis step number:

```
trex-fitter x <config> 'LHscanStep=A:LHscanStepY=B'
```

When all parallel jobs have been completed, merge the results using the following macro:
```bash
root -l 'TRExFitter/scripts/MergeLikelihoodScan2D.C("./<config>")'
```

Note the use of double quotes around the config file path.

The Z-axis maximum of the 2D likelihood scan plot is set by default to the maximum value of the histogram, a different value may be assigned from the command line:

```bash
root -l 'TRExFitter/scripts/MergeLikelihoodScan2D.C("./<config>", 90.0)'
```

Alternatively, specifying only `LHscanStep` will result in a single job processing all y-axis grid points for the given x-coordinate in one job.
Specifying only `LHscanStepY` will likewise process all x-axis grid points for the given y-coordinates in one job.

The same macro can be used to merge the job outputs and produce a final Delta NLL histogram, except that you must specify whether the individual jobs use "X" or "Y"-axis grid points:

```bash
root -l 'TRExFitter/scripts/MergeLikelihoodScan2D.C("./<config>", 90.0, "X")'
```

### Caching (Advanced)

When the likelihood scan is run, `TRExFitter` must first create a combined workspace from all of the regions and generate an asimov dataset.
This can be a time consuming step, but it only needs to be done once.
The command line option `CreateCache` can be added when running the fit to save the workspace and dataset to the hard-drive, and the option `UseCache` can be added when running the likelihood scan to load these objects directly:
```
trex-fitter f <config> 'RunLHscan=FALSE:CreateCache=TRUE'
trex-fitter x <config> 'LHscanStep=0:UseCache=TRUE'
trex-fitter x <config> 'LHscanStep=1:UseCache=TRUE'
trex-fitter x <config> 'LHscanStep=2:UseCache=TRUE'
...
```
Alternatively, the cache can be created when running the first `x`-step job:
```
trex-fitter f <config> 'RunLHscan=FALSE'
trex-fitter x <config> 'LHscanStep=0:CreateCache=TRUE'
trex-fitter x <config> 'LHscanStep=1:UseCache=TRUE'
trex-fitter x <config> 'LHscanStep=2:UseCache=TRUE'
...
```

The caching-method will only be used if it is explicitly requested from the command line with `CreateCache` and `UseCache`.
If a cache already exists on disk and `CreateCache` is called a second time, the cache on disk will be overwritten.
It is important to remember to call `CreateCache` after updating your config file.
Otherwise, calls involving `UseCache` may pick up the old cache and your changes will not propogate to the results.

The above example jobs change trivially for 2D scans.


## Distributing Ranking

If your model has many nuisance parameters (NPs), producing a ranking plot may take a long time (four fits are needed per nuisance parameter).
In such a case it might make sense to parallelize the computation.
You can do this by specifying the name of the nuisance parameter you would calculate the impact for, using the `Ranking` command line argument:

```bash
trex-fitter r <config> Ranking=MySyst
```

This will run the impact calculation only for the `MySyst` nuisance parameter and then save the results in `Fits/NPRanking_Luminosity.txt`.
Instead of specifying the NP by name, you can also do it via an index; for example, `0` will use the first nuisance parameter in your configuration file.
If you decide to parallelize this, make sure to run the ranking for all nuisance parameters.


To collect all the information from the various files, in the end run the following:

```bash
trex-fitter r <config> Ranking=plot
```

## Distributing Validation Plot Production

If you have many validation regions and you need to produce prefit and postfit plots for all of them, building the worskpace and getting the plots can take a very long time.
In this case, you should consider parallelising by using the `Regions` command line option:

```
trex-fitter wfdp <config> Regions=SR,CR,VR_1
trex-fitter wfdp <config> Regions=SR,CR,VR_2
trex-fitter wfdp <config> Regions=SR,CR,VR_3
...
```

Note that each fit needs to have all the relevant fit control and signal regions, in addition to the validation region that we want to plot.
