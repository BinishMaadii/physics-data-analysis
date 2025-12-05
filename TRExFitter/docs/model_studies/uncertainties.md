# Uncertainties

## Introduction
The uncertainties on various parameters are provided in TRExFitter.
Both pre-fit and post-fit uncertainties are estimated using the fit model as stored in the workspace.
For the post-fit uncertainties, the fit results, i.e. the pulls, constraints and correlations of the parameters are taken into account.

## Cut off at 100%

In some cases, an uncertainty can exceed 100%, resulting in a possible negative yield.
This can result in a NaN uncertainty as the PDF cannot go negative.
In the code, if an uncertainty in the yields for a single Sample (as defined in the config) is requested this is protected by flooring the uncertainty at 0, preventing it to go negative.
However, if multiple Samples are combined (e.g. using the `Group` option) and the uncertainty exceed 100%, NaN uncertainties can appear.
