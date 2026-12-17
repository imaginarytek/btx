# modelnet: use the selected build in both release smokes

Main base `92c2a3dee5506cc10908a860c32967eec6884a00`.

The actual shell launchers ran controlled executable markers on macOS arm64. The local-helper smoke went from 1/5 to 5/5 correct selections. The nested GUI URI smoke went from 2/6 to 6/6. Stale/default-path, absent, explicit override and refusal cases were checked. Both changed scripts pass bash -n.

Earlier stages were stubbed. These tests establish executable choice and failure propagation. Full native suite, actual inference, Qt launch, desktop registration and Linux runtime remain outside the evidence.

[smoke-stock.log](smoke-stock.log) · [smoke-candidate.log](smoke-candidate.log) · [uri-stock.log](uri-stock.log) · [uri-candidate.log](uri-candidate.log) · [qualifier.py](qualifier.py) · [uri_qualifier.py](uri_qualifier.py)
