#!/usr/bin/python
# Python script for calling all other executables and using output
# James Palmer

import sys
import subprocess

if len(sys.argv) != 2:
    sys.exit("ERROR: Needs 1 command-line argument.")
else:
    target_domain = sys.argv[1]
    print("Retrieving", target_domain, "emails...")
    subprocess.run(["./email_finder_prospeo", target_domain])
    with open("email_list.txt", "r") as email_file:
        emails = [line.strip() for line in email_file]
    # print("Emails gathered:")
    # for line in emails:
    #     print(line)
    subprocess.run("./script_generator")
