# Likelihood Scanning

The likelihood scan can be performed with the fit, or independently. For complex analyses that take a long time to run, several options have been introduced to help return results quicker.
To perform the fit without the likelihood scan:
```
trex-fitter f <config> 'RunLHscan=FALSE'
```
The likelihood scan does not require a fit to be performed first, and can be done with option x:
```
trex-fitter x <config>
```

If you have many points in your likelihood scan, or you are running a 2D scan, you should consider parallelising your processing [as described here](../running/distribute.md#distributing-likelihood-scans).
