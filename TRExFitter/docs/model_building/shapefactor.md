## ShapeFactor example
* The following scripts create example histograms in `exampleDataDriven` directory and execute `trex-fitter` using `config/dataDriven.config`
* The example contains a control region and signal region with two bins. The shape of one of the background samples is estimated using the ShapeFactor:
```
python macros/makeDataDriven.py
python macros/runDataDrivenExample.py
```
The results are in `JobDataDriven`
