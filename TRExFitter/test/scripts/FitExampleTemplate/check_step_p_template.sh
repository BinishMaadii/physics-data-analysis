#!/bin/bash
diff -w -I "libSM.so" -I "libASImage" -I "png file FitExampleTemplate" -I "library compiled with" -I "Version:" -I "Inferring initial errors" LOG_TEMPLATE_p test/logs/FitExampleTemplate/LOG_TEMPLATE_p && for file in `ls FitExampleTemplate/Tables/*postFit.txt`; do diff -w $file test/reference/$file; done
