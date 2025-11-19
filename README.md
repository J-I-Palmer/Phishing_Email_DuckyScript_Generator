# DuckyScript Generator for Sending Phishing Emails
## James Palmer

In order to use the email finder programs, you must add .txt files named in the
following convention: \<API\_NAME\>\_key.txt

The hunter.io implementation currently does not work because the free plan only
allows for a maximum of 10 emails in its requests.

Static code analysis is currently performed on a locally hosted virtual machine
that uses [Cppcheck](https://cppcheck.sourceforge.io/). The pipeline also runs
[Syft](https://github.com/anchore/syft) and 
[Grype](https://github.com/anchore/grype) for creating an SBOM and checking 
dependencies for known vulnerabilities.

Make sure to have libcpprest-dev downloaded before attempting to run the pipeline.