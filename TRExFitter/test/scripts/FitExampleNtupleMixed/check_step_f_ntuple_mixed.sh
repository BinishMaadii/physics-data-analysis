#!/bin/bash
diff -w -I "Real time"  -I "RooRealVar::" -I "mkdir" -I "libSM.so" -I "libASImage" -I "png file FitExampleNtuple" -I "using CPU computation library" -I "Version:" LOG_NTUPLE_MIXED_f test/logs/FitExampleNtuple/LOG_NTUPLE_MIXED_f
