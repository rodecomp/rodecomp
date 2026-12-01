# Vendored Python packages

The build scripts need nothing but Python 3.11+: third-party modules they use live here, unmodified.

| Package | Version | License | Source |
|---|---|---|---|
| `pefile.py`, `ordlookup/` | 2024.8.26 | MIT (`LICENSE.pefile`) | https://pypi.org/project/pefile/2024.8.26/ |

To update: download the sdist of the new version from PyPI, replace `pefile.py` and `ordlookup/*.py`
with its copies, and update the version above.
