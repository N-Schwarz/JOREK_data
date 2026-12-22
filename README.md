# JOREK_data

Reference data for JOREK regression tests, stored as tar archives.

Large binary files (archives, HDF5/restart files, images) are tracked with
[Git LFS](https://git-lfs.com); see `.gitattributes` for the full list.

## Getting the data

```sh
git lfs install            # once per machine
git clone git@github.com:N-Schwarz/JOREK_data.git
```

To clone without downloading LFS files, then fetch only what you need:

```sh
GIT_LFS_SKIP_SMUDGE=1 git clone git@github.com:N-Schwarz/JOREK_data.git
cd JOREK_data
git lfs pull --include="<path/to/test>.tar.gz"
```

## Adding a test archive

```sh
git add <test_name>.tar.gz
git lfs ls-files           # check the archive is stored in LFS
git commit -m "Add reference data for <test_name>"
git push
```

