# Alternative approach to the template morphing for profile likelihood fits

## Introduction
An alternative approach compared to the approach described in [morphing](morphing.md) is available for a template fit.
In the alternative approach, one of the templates is considered a nominal template, while the other templates are provided as `GHOST` samples.
Then, a `ShapeFactor`, a free normalisation parameter per bin, is added to the nominal template.
The normalisation parameter for each bin is then replaced with a formula that captures the bin yield dependence in each bin as a function of the template parameter.
In this approach, a two-dimensional templates can be used as an input.

## Details of the implementation
To use this template morphing approach, the users need to provide a set of samples representing the templates and their values.
This is done by passing the `Template` option for the samples in the form of `templateName:templateValue` for one-dimensional templates and in the form of `templateName1:templateValue1,templateName2:templateValue2`, e.g. `Template: topWidth:1.0,topMass:172.5`.
Note that you can aslo prefit the option with `target@`, e.g. `Template: Signal_1p5_172p5@topWidth:1.0,topMass:172.5`.
This is needed if you habe multiple samples with the same template parametrisation.
Exactly one of the templates per target should be a SIGNAL sample, all the other templates should be GHOST samples.
The template parameters do not need to be added as new NormFactors, these will be added automatically.
After processing the inputs during the `h` or `n` steps, a new processing step, step `t`, needs to be run.
This step calculates the parametrisation for each bin for each region where the templates are provided.
After the step is finished, a new folder called `Templates/` will be created.
The folder will contain the plots from the 1D or 2D fits for each region and each bin.
Additionally, a txt file will be created that contains the summary of the fitted formulae and dependencies in each bin that will then be used for the reparametrisation.
Currently, only linear, quadratic, cubic and quartic dependency per bin is supported.

A configuration block called `Morphing` is available to control some of the aspects of the per-bin fits.
`FitFunction` can be set to `LINEAR` or `QUADRATIC` to set the functional form in the fits.
`ParamStartValue` and `ParamLimits` are options that can be set to help the per-bin fit converge.
`ParamRangeScale` option can be set to tell the code to adjust the values of the morphing parameter ranges that are automatically assigned.
Finally, `Chi2WarningLimit`, controls the value of goodness-of-fit for the per-bin fits at which a warning is printed.

## Example

An example configuration that represents a 2D fit of top-quark mass and width is provided as a CI test.
To prepare the histograms, run

```bash
trex-fitter h test/configs/FitExampleTemplate.config
```

Now, to get the parametrisation, run the `t` step

```bash
trex-fitter t test/configs/FitExampleTemplate.config
```

The newly generated folder `Templates/` shows the results of the fits in the individual bins.
Some of the example fits can be found below

![bin13](img/shapefactor_morphing/Bin_13.png)
![bin20](img/shapefactor_morphing/Bin_20.png)

Check also the txt file with the summary of the parametrisation in `Templates/Pamametrization.txt` file.

To get the workspace and run the fit, run the usual steps
```bash
trex-fitter wf test/configs/FitExampleTemplate.config
```

You will see that the results now contain the fitted values for both of the templates.
The usual plotting steps, `d` and `f` are also supported.

!!! tip "ShapeFactor reparametrisation"
  As part of the process relies on reparametrising the ShapeFactors, this option is exposed also to the users via the `Expression` option in the ShapeFactor block.
