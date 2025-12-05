# Goodness-of-fit calculation

## Saturated model

Whenever a fit procedure is used, it is important to check the Goodness-of-fit (GoF) status.
GoF is a metric that quantifies how well the fit model describes the observed data.
If the GoF assigns a very small probability, the model should be checked.

For a long time a very ad hoc GoF test was implemented in `TRExFitter`, which compared the likelihood values for the fit to data and a fit to Asimov dataset.
This is obviously not a proper test.
The proper test is provided by [saturated model](http://www.physics.ucla.edu/~cousins/stats/cousins_saturated.pdf).
In this test, the likelihoods of two fits are compared.
One is obtained by fitting the data with the nominal model.
The other one is obtained by fitting the same data with the so-called _saturated model_, a model that has enough freedom that it will fit the data perfectly, without requiring nuisance parameter pulls that would result in likelihood penalties due to the associated constraint terms.
In other words, the saturated model is a modified model with sufficient expressiveness to exactly describe data.
The ratio of these two likelihoods follows the $\chi^2$ distribution asymptotically (Wilks theorem), and thus can be used in a standard GoF test.
To further compare it to the $\chi^2$ test, the saturated model represents $\chi^2 = 0$ (perfect agreement).
It can also be viewed as the constant term $c$ that is removed from the full likelihood
$$
 -2\ln L(\mu) = \chi^2(\mu) + c
$$

### TRExFitter implementation

TRExFitter now uses xRooFit implementation of the goodness-of-fit estimate using the saturated model. This implementation does not run any separate fit but directly computes the negative log-likelihood value from the model and the postfit results.

The probability from the GoF estimate is printed during the `f` step, see e.g.:

```bash
=== INFO::TRExFit::PerformFit: ----------------------- -------------------------- -----------------------
=== INFO::TRExFit::PerformFit: ----------------------- GOODNESS OF FIT EVALUATION -----------------------
=== INFO::TRExFit::PerformFit:   probability = 0.686936
=== INFO::TRExFit::PerformFit: ----------------------- -------------------------- -----------------------
```
