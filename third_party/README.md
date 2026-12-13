# Third-party source checkouts

Large upstream source trees are fetched locally and are not committed into this repository.

Run `bash scripts/fetch_glibc.sh` to fetch the selected upstream GNU glibc 2.44 stable branch into `third_party/glibc/`.

The checkout is reproducible by branch name but may advance with upstream stable fixes. Record the resolved commit SHA in the port's build manifest when producing a tested build.
