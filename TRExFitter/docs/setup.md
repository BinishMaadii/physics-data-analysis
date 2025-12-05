# Setting up TRExFitter

## Using StatAnalysis - Stable (Recommended)

The [`StatAnalysis`](https://gitlab.cern.ch/atlas/StatAnalysis) project provides `TRExFitter` (alongside other packages) via CVMFS and dedicated images.

You should use `asetup` to obtain a suitable version of `StatAnalysis` (branch `0.4`), which will contain TRExFitter.

If you are on `EL9` operating system and want latest tagged `TRExFitter` version, you should run:

```bash
setupATLAS
asetup StatAnalysis,0.4.0 # for a tagged version, or asetup StatAnalysis,0.4,latest for the nightly
```

In case you want to use a release of TRExFitter that is older than `v4.27`, you should run in a `CentOS7` container:

```bash
setupATLAS -c centos7
asetup StatAnalysis,0.2,latest
```

If you are on `CentOS7` and want to run the latest tagged `TRExFitter` version, you should run in an `EL9` container:

```bash
setupATLAS -c el9
asetup StatAnalysis,0.4.3
```

In case you want to use a release of TRExFitter that is older than `v4.27`, you should simply run:

```bash
setupATLAS
asetup StatAnalysis,0.2,latest
```

### Word of Warning

The `latest` release from `StatAnalysis` is a nightly release and so it is not guranteed to be stable.
Hence, if you run into issues, consider consulting the
[StatAnalysis repository](https://gitlab.cern.ch/atlas/StatAnalysis) to find the most recent
stable (tagged) release of the branch you need.

### Bleeding edge TRExFitter

If you want to use the master branch of `TRExFitter` rather than the latest tagged version, you should set-up `TRExFitter` as described in the [the next section](#building-trexfitter-from-source).

## Building TRExFitter from source

You can also build `TRExFitter` from source.

### Obtaining the package

Assuming your machine uses `EL9` OS and has access to cvmfs (e.g. lxplus) you should first do

```bash
setupATLAS
lsetup git
```

To obtain the code simply clone the repository (you can also use different protocol)

```bash
git clone --recursive ssh://git@gitlab.cern.ch:7999/TRExStats/TRExFitter.git
cd TRExFitter
# Install extension needed to handle large files used in CI tests
git lfs install
cd -
```

To get a specific tag, do the following:
```
cd TRExFitter && git checkout <tag number> && cd -
```

The following assumes you are within the `TRExFitter` directory.

If it is your first time cloning the code, you also need to download the submodules using:

```bash
git submodule init
git submodule update
```

Each time the submodule changes, you need to repeat the `git submodule update` command.

If you are not on `EL9` OS and want to build from master, you should consider using containers (e.g. `setupATLAS -c el9`).

### Environment Setup

**This is essential to get the correct paths for TRExFitter from your cloned version**

You should be inside the `TRExFitter` directory.
You can set up the correct environment from the provided `setup.sh` script:

```bash
source setup.sh
```
This will do the following:

- Set-up `StatAnalysis`  to get the correct versions of all dependancies (will check your OS to decide which branch of `StatAnalysis`)
- Change all `TRExFitter` aliases to use the cloned code (instead of code tagged in `StatAnalysis`)

### Compiling the code

To compile the code:

1. Create a new build directory with `mkdir build && cd build`
2. Run cmake with `cmake ../`
3. Compile the code with `cmake --build ./`

The resulting binary file will appear in `bin/` directory and will use `util/trex-fitter.cc` as the main code.

**Tip:** To recompile the code, directly from the main directory, a simple command is:
```bash
cd build/ && cmake --build ./ && cd ../
```
or simply using the alias defined in the `setup.sh` script:
```bash
trex-make
```

## Using a Docker image

[`StatAnalysis`](https://gitlab.cern.ch/atlas/StatAnalysis) provides Docker images that can also be used to run `TRExFitter` inside of a container.
The images can be found in the [container registry](https://gitlab.cern.ch/atlas/StatAnalysis/container_registry) and follow the same versioning scheme as the rest of StatAnalysis.

!!! deprecation warning
    TRExFitter also used to provide a dedicated set of images prior to StatAnalysis.
    These are being deprecated, with the last tag planned for TRExFitter-00-04-32.
    Please switch to using StatAnalysis images instead as described here.

If you are running on lxplus, you can use Apptainer (formerly called Singularity):

```bash
apptainer run --contain -B /tmp --pwd ${PWD} docker://gitlab-registry.cern.ch/atlas/statanalysis:0-4
```

Change the `0-4` (which is equivalent to `0.4,latest`) to the specific version you want.
In the container you will directly have the `trex-fitter` executable.
If you cannot see your local folders, you might need to mount them via the `-B` flag.

You can also use Docker, for example on your own machine.
One example for launching a container with it is the following:
```bash
docker run -it --rm -v$PWD:/workdir gitlab-registry.cern.ch/atlas/statanalysis:0-4
```

This also mounts the current directory into `/workdir` in the container (which is the folder you land in when you launch).

## Working from a Fork (Advanced)

If you are working from a fork, due to the git large file storage (LFS) you might need to do the following steps to update the code
```bash
git lfs fetch --all upstream
git fetch upstream
git rebase upstream/master
```

Note that LFS does not work with Kerberos, it is recommended to use ssh protocol for the interaction with the gitlab server.
