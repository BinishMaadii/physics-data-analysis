# Smooth Systematic histograms

This package can be built with/without atlas analysisbase release.   

## Setup ATLAS release:
```
export ATLAS_LOCAL_ROOT_BASE=/cvmfs/atlas.cern.ch/repo/ATLASLocalRootBase  
source ${ATLAS_LOCAL_ROOT_BASE}/user/atlasLocalSetup.sh    
asetup AnalysisBase,21.2.174,here 
```
## Build package
* To build the package
```
clone https://:@gitlab.cern.ch:8443/atlas-phys/exot/CommonSystSmoothingTool.git       
mkdir build    
dd build  
cmake ../   
make       
cd ../
```

* To test the package
```
source build/x86_64*/setup.sh
mkdir runSmooth/    
cd runSmooth/   
ln -s ../CommonSystSmoothingTool/share/13TeV_TwoLepton_2tag2pjet_150ptv_SR_mvaTEST.root  
python ../CommonSystSmoothingTool/python/testSmooth.py  --methods smoothRebinParabolic smoothRebinMonotonic    
```


These is a test root file in the `share/` directory.   

# Use as a library

[Integration with other tools](doc/use_as_library.md)


## Standalone usage  
[Use as a standalone tool](doc/use_as_standalone.md)


## Which smoothing method to use?  
This tool provides several smoothing methods
- Predefined methods: 
    - From `WSM` and `RF`
        - [x] smoothRebinParabolic 
        - [x] smoothRebinMonotonic
        - [x] smoothRatioUniformKernel    
        - [x] smoothDeltaUniformKernel
        - [x] smoothRatioGaussKernel
        - [x] smoothDeltaGaussKernel
    - From `TRExFitter`
        - [x] smoothTtresDependent   
        - [x] smoothTtresIndependent
        - [x] smoothTRExDefault
        - [x] smoothTchannel


- Configure smoothing tool: Chose one of the smoothing methods  

## Description of the smoothing algorithms available
[Detailed description of the algorithms](doc/algorithm_description.md)

## Including Errors in smoothed systematics variations.
Different treatments for the error of the smoothed histogram can be configured with
the an enum `SmoothedHistErrors`. Three options are available to either set the error
to zero (`SmoothedHistErrors::NoErrors`, which is the default), to take the errors from the original histogram
(`SmoothedHistErrors::Original`), or to propagate the errors according to the
smoothing algorithm (`SmoothedHistErrors::Propagated`). The last of the three
is not supported for all smoothing algorithms yet. 

* If you don't want to keep Stats for smoothed variations use:    
    ```
    smoothTool.Smooth(hnom, (TH1*)hsys->Clone("hsmooth"), "smoothRebinParabolic", SmoothedHistErrors::NoErrors);
    ```  
* If you want to keep Stats for smoothed variations:
    ```
    smoothTool.Smooth(hnom, (TH1*)hsys->Clone("hsmooth"), "smoothRebinParabolic", SmoothedHistErrors::Original);
    ```  
    Users using methond from `TRExFitter` should use this  `SmoothedHistErrors::Original` to keep the original behaviour of smoothing methods.  



