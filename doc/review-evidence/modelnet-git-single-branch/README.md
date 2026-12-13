# Local ModelNet Git clone qualification

Base `7bb07f2c99bdb4e1dd5dc125343bb1c4ab9ce06a`. Candidate `656c786d1d50f19e511ed1ea39c35f4cb7f94b0e`.

With Apple Git 2.50.1 on macOS arm64, the same six-case local push and clone fixture improved from 4/6 to 6/6. Stock returned success without checking out the sole custom branch, with and without a tag. The candidate checked out that branch and read the committed file in both cases. Main and master priority, explicit branch recovery, and ambiguous multi-branch behavior stayed intact. The existing helper suite passed. All six cases and the journal-status suite also passed in composition with #1379.

## Reproduction

Copy the proposed test file into the exact base checkout and run `python3 -B contrib/modelnet/test_git_remote_btx_clone.py -v` on both revisions. The fixture invokes actual local Git with isolated repositories, temporary local remotes and private Git configuration. The new regression catches the missing checked-out file in the two single-branch cases.

- [Stock clone cases](stock.log)
- [Candidate clone cases](candidate.log)
- [Existing Git helper suite](existing-helper.log)
- [Clone cases composed with #1379](composed.log)
- [Journal-status suite composed with #1379](composed-state.log)

Used temporary local ModelNet remotes and ordinary SHA-1 Git repositories. No network remote, installed archive, Linux or Windows runtime, or interrupted journal recovery was tested.
