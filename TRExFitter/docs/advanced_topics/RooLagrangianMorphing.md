# `RooLagrangianMorphing`

`TRExFitter` can relate NormFactors via an expression, which can be
automatically generated with
[RooLagrangianMorphing](https://gitlab.cern.ch/cburgard/RooLagrangianMorphing).

You can use the `test/printweightexpressions.py` script to generate
weights for use. Here, you will probably need to modify the Lagrangian
used. For further information, refer to the tools own documentation.

If you execute the default verson, you will end up with something like

    SM_0.000000_dtilde_1.000000 = -1*(SM * dtilde) + 1*(dtilde * dtilde)
    SM_1.000000_dtilde_0.000000 = 1*(SM * SM)-1*(SM * dtilde)
    SM_1.000000_dtilde_1.000000 =  + 1*(SM * dtilde)

These are the expressions that you need to insert into the `TRExFitter` configuration.

# Details on `printweightstrings.py`

In this script, the physics process is described. You need to define
the couplings in each vertex. The default version just contains one
vertex with two couplings, `SM` and `dtilde`.  The morphing function
itself will expend the matrix element squared and determine how many
terms you have, and thus how many input samples you need. In this
case, it will be 3.

# Details on the `TRExFitter` config

You need to include all of your samples in the config. Furthermore,
you must define you parameter of interest (POI) as a NormFactor. Here
it is just 1, namely `dtilde`.  Finally, all the input samples for the
morphing must be related to this POI. This relation is the weights
that the moprhing prints for you.

```yaml
NormFactor: sig-sm
  Title: sig-sm
  Samples: sig-sm
  Expression:  1*(SM * SM)-1*(SM * dtilde)

NormFactor: sig-mix
  Title: sig-mix
  Samples: sig-mix
  Expression:  + 1*(SM * dtilde)

NormFactor: sig-bsm
  Title: sig-bsm
  Samples: sig-bsm
  Expression:  -1*(SM * dtilde) + 1*(dtilde * dtilde)
```
