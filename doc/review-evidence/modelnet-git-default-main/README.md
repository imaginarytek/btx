# modelnet: check out the only custom branch by default

Main base `92c2a3dee5506cc10908a860c32967eec6884a00`.

Actual Apple Git 2.50.1 on macOS arm64. The matched local-clone fixture improved from 4/6 to 6/6. Both affected clones checked out the only custom branch and read the committed file, with and without a tag. Main/master priority, explicit branch checkout and multiple-branch handling passed. The existing helper suite also passed.

Uses local SHA-1 Git remotes and the source helper. Installed binaries, network remotes and Linux or Windows runtime remain outside the evidence.

[clone-stock.log](clone-stock.log) · [clone-candidate.log](clone-candidate.log) · [clone-existing.log](clone-existing.log)
