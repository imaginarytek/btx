# Ship the ModelNet generation guide and adapter

The public Apple Silicon v0.34.18 archive at `6a971bc6190155bb3204bcf7fdac9389916c31a4` has the expected SHA-256. Its quick-start links to the ModelNet generation guide, and the guide and executable adapter are absent. [Official archive inventory](official.log)

On macOS ARM64 and Python 3.12.12, the package fixture on main `92c2a3dee5506cc10908a860c32967eec6884a00` omitted both files. Adding them to the shared support inventory makes the generated Linux-format tarball contain the exact guide and adapter bytes with adapter mode 0755. The extracted adapter returns exit 2 and the expected `NOT_RUN` verdict without a local backend. The existing Linux archive and Mac Metal archive controls both passed. The packager controls use inert binary fixtures. The public release archive and real inference were outside the candidate test.

The original [inventory exercise](https://github.com/imaginarytek/btx/blob/42c27af29c17aa9a146940bd6778ec2ddb2be104/doc/review-evidence/modelnet-generation-archive-1212/reproduce.py) runs on the current source as `python3.12 -B reproduce.py SOURCE_TREE`.

[Stock log](stock.log) · [Candidate log](candidate.log) · [Package controls](control.log)
