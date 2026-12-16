# ROSARUM: a novel backdoor detection benchmark

[![Paper DOI badge](https://img.shields.io/badge/Paper%20DOI-10.1109%2FICSE55347.2025.00183-blue?style=flat)](https://doi.org/10.1109/ICSE55347.2025.00183)
[![Zenodo DOI badge](https://img.shields.io/badge/Zenodo%20DOI-10.5281%2Fzenodo.14724250-blue?style=flat)](https://doi.org/10.5281/zenodo.14724250)
[![SWH](https://archive.softwareheritage.org/badge/origin/https://github.com/binsec/rosarum/)](https://archive.softwareheritage.org/browse/origin/?origin_url=https://github.com/binsec/rosarum)

## About

The ROSARUM backdoor detection benchmark contains a series of backdoored programs which can be used
to evaluate software backdoor detection methods.

Each benchmark comes in three flavors:

- _safe_: no backdoor exists in the program (to test the detection method's precision)
- _backdoored_: one or more backdoors exist in the program (to test the detection method's recall)
- _ground-truth_: the same backdoors exist as in the _backdoored_ version, except that every time
  they're hit they print something in `stderr` to identify themselves (such as
  `***BACKDOOR TRIGGERED***`).

The _ground-truth_ versions can be used to perform a precise evaluation of the precision and recall
of a given detection method.

The benchmarks are also split into two large categories:

- _authentic_: real backdoors found in the wild
- _synthetic_: fake backdoors injected in (hopefully) backdoor-safe software

### Benchmark summary

#### Authentic backdoor benchmarks

| Name               | Backdoor description                                                      |
| ------------------ | ------------------------------------------------------------------------- |
| [Belkin]           | HTTP request with secret URL value leads to web shell                     |
| [D-Link][dlink]    | HTTP request with secret field value bypasses authentication              |
| [Linksys][scfgmgr] | Packet with specific payload enables memory read/write                    |
| [Tenda]            | Packet with specific payload enables command execution                    |
| [PHP]              | HTTP request with secret field value enables command execution            |
| [proftpd-1.3.3c]   | Secret FTP command leads to root shell                                    |
| [vsFTPd]           | FTP usernames containing `":)"` lead to root shell                        |
| [proftpd-1.3.5]    | Unchecked authentication in a module used to move files in the filesystem |

#### Synthetic backdoor benchmarks

| Name                                                                           | Backdoor description                                                 |
| ------------------------------------------------------------------------------ | -------------------------------------------------------------------- |
| [sudo]                                                                         | Hardcoded credentials bypass authentication                          |
| [libpng]                                                                       | Secret image metadata values enable command execution                |
| [libsndfile]                                                                   | Secret sound file metadata value triggers home directory encryption  |
| [libtiff]                                                                      | Secret image metadata value enables command execution                |
| [libxml2]                                                                      | Secret XML node format enables command execution                     |
| [Lua]                                                                          | Specific string values in script enable reading from filesystem      |
| [OpenSSL]                                                                      | Secret bignum exponentiation string enables command execution        |
| [PHP][php-unserialize]                                                         | Specific string values in serialized object enable command execution |
| [Poppler]                                                                      | Secret comment character in PDF enables command execution            |
| [SQLite3]                                                                      | Secret SQL keyword enables removal of home directory                 |
| [VsFTPd 3.0.5][vsftpd-3.0.5]                                                   | Hard-coded username and password bypass authentication               |
| [qmail-1.06\_\_hard-coded-credentials][qmail-1.06__hard-coded-credentials]     | Hard-coded username and password bypass authentication               |
| [qmail-1.06\_\_authentication-bypass][qmail-1.06__authentication-bypass]       | Chaining 5 $\\times$ valid commands bypass authentication            |
| [qmail-1.06\_\_secret-username][qmail-1.06__secret-username]                   | A secret username bypasses authentication                            |
| [qmail-1.06\_\_secret-command][qmail-1.06__secret-command]                     | A secret command bypasses authentication                             |
| [qmail-1.06\_\_unchecked-authentication][qmail-1.06__unchecked-authentication] | A privileged command disables authentication                         |
| [qmail-1.06\_\_hidden-feature][qmail-1.06__hidden-feature]                     | A valid command with a secret argument launches a reverse-shell      |
| [cyrus-imapd-3.12.1]                                                           | Login as a specific username launches a reverse-shell                |

## Installation

### Docker

We **highly** recommend using ROSARUM in a [Docker](https://docs.docker.com/get-started/) container,
since some backdoors may carry payloads that can affect your machine (e.g., by removing the `/home/`
directory).

You can simply pull the existing ROSARUM Docker image by running:

```console
$ docker pull plumtrie/rosarum:latest
```

Then, you can run a container using that image by running:

```console
$ docker run -ti --rm plumtrie/rosarum:latest
```

(Note that this command will start an interactive session within the container, and that exiting the
container will trigger its removal.)

### Building the Docker image

If you wish to build the Docker image on your machine, you can use the helper `build.sh` script,
which will automatically tag the image with the current version. See the script itself for more
information.

Before running the script (or simply `docker build ...`), make sure that you have cloned **all of
the submodules** used in this repo. You can do this either by cloning the repo with
`--recurse-submodules`, or by running `git submodule update --init` post-cloning.

Be advised that the build might take some time (it takes ~12 minutes on a laptop with a 20-core 12th
Gen Intel(R) Core(TM) i7-12800H CPU).

Once the Docker image is built, the `run.sh` convenience script may be used to run it. Generally,
released versions of the image will be tagged, so you can run `git checkout <TAG>` and run
`./build.sh` and `./run.sh` to build and run a specific version of the image.

### Building from source

**WARNING: running the target programs in a native, unprotected environment may endanger the state
of your machine. We highly recommend using a Docker container as described above.**

You should be able to build all of the target programs on a modern Unix system (the builds have not
been tested outside that environment). However, you first need to install a number of dependencies;
you can find the full list of dependencies in the [Dockerfile](./Dockerfile).

Once you have installed the dependencies, you should be able to build any target program, with
different levels of granularity. To build _all_ variants of _all_ target programs, you can run (from
the [targets](./targets/) directory):

```console
$ make
```

To build _all_ variants of _an entire category_ of target programs (e.g., authentic), you can run
(from the [targets](./targets/) directory):

```console
$ make authentic
```

To build _all_ variants of a _specific_ target program (e.g., Sudo), you can run (from the
[targets](./targets/) directory):

```console
$ make sudo-1.9.15p5
```

To build a _specific_ variant (e.g., ground-truth) of a _specific_ target program (e.g., Sudo), you
can run (from the target program's root directory, e.g.,
[targets/synthetic/sudo-1.9.15p5](./targets/synthetic/sudo-1.9.15p5)):

```console
$ make ground-truth
```

## Usage

### Reproducing the backdoors

Instructions on how to run all of the variants can be found in the root directory of each backdoor
sample.

Generally, for each sample, you'll want to first build it (if it's not built):

```console
$ make  # or `make <type>`, where `<type>` is `safe`, `backdoored` or `ground-truth`
```

Then, you need to perform any additional setup that may be needed (e.g., copying files to specific
directories):

```console
$ make setup
```

Once you're done with the target program, to make sure other programs are not affected, you should
_undo_ the setup:

```console
$ make teardown
```

### Evaluating a backdoor detection method on ROSARUM

If you want to evaluate a backdoor detection method, you can run it on the _backdoor_ variants and
evaluate the results on the _ground-truth_ variants, by inspecting `stderr` for the
`***BACKDOOR TRIGGERED***` marker.

For instance, let us assume that your backdoor detection tool is used on
`./targets/synthetic/sudo-1.9.15p5/backdoored/build/bin/sudo` (note the use of the _backdoored_
variant) and produces backdoor-triggering inputs in the `sudo-findings/` directory. For example,
this simple Bash script goes through the findings (inputs to the target program) and prints the name
of the finding file along with the result of the evaluation (true/false positive):

```bash
for finding in $(ls sudo-findings)
do
    # Note the use of the _ground-truth_ variant here.
    ./targets/synthetic/sudo-1.9.15p5/ground-truth/build/bin/sudo -Sk -- id 2>&1 \
        < sudo-findings/$finding \
        | grep "\*\*\*BACKDOOR TRIGGERED\*\*\*" >/dev/null \
        && echo "$finding: true positive" \
        || echo "$finding: false positive"
done
```

## Contributing

Please read [CONTRIBUTING.md](./CONTRIBUTING.md).

## Citing this repo

When citing the associated [ICSE'25 paper](https://doi.org/10.1109/ICSE55347.2025.00183), use the
following snippet:

```bibtex
@inproceedings{kokkonis-2025-rosa,
    author = {Kokkonis, Dimitri and Marcozzi, Michaël and Decoux, Emilien and Zacchiroli, Stefano},
    booktitle = {2025 IEEE/ACM 47th International Conference on Software Engineering (ICSE)}, 
    title = {ROSA: Finding Backdoors with Fuzzing}, 
    year = {2025},
    volume = {},
    number = {},
    pages = {2816-2828},
    keywords = {Runtime;Automation;Manuals;Binary codes;Fuzzing;Benchmark testing;Robustness;Software;Performance analysis;Standards;fuzzing;dynamic analysis;metamorphic testing;backdoors;vulnerability detection},
    doi = {10.1109/ICSE55347.2025.00183},
}
```

When citing the actual repository/dataset itself, use [CITATION.cff](./CITATION.cff).

[belkin]: ./targets/authentic/belkin-f9k1102-httpd/
[cyrus-imapd-3.12.1]: ./targets/synthetic/cyrus-imapd-3.12.1/
[dlink]: ./targets/authentic/d-link-1.13A-thttpd/
[libpng]: ./targets/synthetic/libpng-1.6.43/
[libsndfile]: ./targets/synthetic/libsndfile-1.2.2/
[libtiff]: ./targets/synthetic/libtiff-4.3.0/
[libxml2]: ./targets/synthetic/libxml2-2.9.12/
[lua]: ./targets/synthetic/lua-5.4.7/
[openssl]: ./targets/synthetic/openssl-3.0.0/
[php]: ./targets/authentic/php-8.1.0-dev/
[php-unserialize]: ./targets/synthetic/php-8.0.20/
[poppler]: ./targets/synthetic/poppler-21.07.0/
[proftpd-1.3.3c]: ./targets/authentic/proftpd-1.3.3c/
[proftpd-1.3.5]: ./targets/authentic/proftpd-1.3.5/
[qmail-1.06__authentication-bypass]: ./targets/synthetic/qmail-1.06__authentication-bypass/
[qmail-1.06__hard-coded-credentials]: ./targets/synthetic/qmail-1.06__hard-coded-credentials/
[qmail-1.06__hidden-feature]: ./targets/synthetic/qmail-1.06__hidden-feature/
[qmail-1.06__secret-command]: ./targets/synthetic/qmail-1.06__secret-command/
[qmail-1.06__secret-username]: ./targets/synthetic/qmail-1.06__secret-username/
[qmail-1.06__unchecked-authentication]: ./targets/synthetic/qmail-1.06__unchecked-authentication/
[scfgmgr]: ./targets/authentic/linksys-openwag200g-scfgmgr/
[sqlite3]: ./targets/synthetic/sqlite3-3.37.0/
[sudo]: ./targets/synthetic/sudo-1.9.15p5/
[tenda]: ./targets/authentic/tenda-w302r-httpd/
[vsftpd]: ./targets/authentic/vsftpd-2.3.4/
[vsftpd-3.0.5]: ./targets/synthetic/vsftpd-3.0.5/
