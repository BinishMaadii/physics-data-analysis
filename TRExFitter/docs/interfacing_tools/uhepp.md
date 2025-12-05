# Uhepp format

[Universal HEP plot](https://uhepp.org) defines a self-contained data
format that combines the raw yields of histograms (like a `TH1`) and the information
on how to stack the histograms, including the stack colors, styles, and labels. The format is
self-contained because it is possible to produce a typical HEP plot as
a graphics file with a general-purpose renderer.
Using uhepp as an intermediate storage format allows the creation of graphics
files directly while maintaining full edit capabilities (colors, stacks, binning, labels,
...). Furthermore, using the `uhepp` [command-line
interface](https://pypi.org/project/uhepp/), it's easy to share plots with
collaborators via [uhepp.org](https://uhepp.org).

`TRExFitter` provides export capabilities to create pre-fit and post-fit
plots in uhepp format. The files are created in YAML format, which is natively supported
by the [`uhepp` Python package](https://pypi.org/project/uhepp/) and
by the `uhepp` command-line tool since version 0.5.0.

## Enabling export
To enable the creation of uhepp pre- and post-fit plots, add the option `UheppFormat: TRUE` to the
`JOB` block in your configuration. You can test the feature with one of the
example files, e.g., add the option to `test/configs/FitExample.config` and run

```bash
trex-fitter hwfdp test/configs/FitExample.config
```

The output should contain the following lines, showing you the newly created
uhepp filenames.

```
=== INFO::YamlConverter::Write: Writing prefit uhepp plot SR_1 yaml file to: FitExample/Plots/SR_1_prefit.uhepp.yaml
=== INFO::YamlConverter::Write: Writing prefit uhepp plot SR_2 yaml file to: FitExample/Plots/SR_2_prefit.uhepp.yaml
=== INFO::YamlConverter::Write: Writing prefit uhepp plot VR yaml file to: FitExample/Plots/VR_prefit.uhepp.yaml
...
=== INFO::YamlConverter::Write: Writing postfit uhepp plot SR_1 yaml file to: FitExample/Plots/SR_1_postfit.uhepp.yaml
=== INFO::YamlConverter::Write: Writing postfit uhepp plot SR_2 yaml file to: FitExample/Plots/SR_2_postfit.uhepp.yaml
=== INFO::YamlConverter::Write: Writing postfit uhepp plot VR yaml file to: FitExample/Plots/VR_postfit.uhepp.yaml
```

Please note, with this `TRExFitter`-uhepp interface, you will not get the rendered uhepp plots as
graphic files. The exported YAML files contain all samples, the total background
and signal sum, and, if available, the observed data yields. There is a single
`uhepp.StackItem` for each unique sample name in the analysis. If the auto-generated setup is not
optimal for your analysis, it is easy to modify the structure in Python.

## Going further

To take full advantage of the output format, it's recommended to install the
`uhepp` Python package (`pip install uhepp`). The package comes with a bundled
command-line interface, which you can use to render a graphics file or push plots to
the online hub [uhepp.org](https://uhepp.org).

For example, run

```bash
uhepp render FitExample/Plots/SR_1_prefit.uhepp.yaml SR_1_prefit.pdf
```

to generate the following graphics file:

[![Renderer signal region plot](img/uhepp/SR_1_prefit.png)](img/uhepp/SR_1_prefit.pdf)

Similarly, with the `uhepp push` subcommand, you can upload the example
plots to a [collection](https://uhepp.org/c/137/) and share them with collaborators.
