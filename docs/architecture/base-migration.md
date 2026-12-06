# Decision 0001 — Debian only

Date: 2026-12-03. The official user amendment replaces the original base.

PlainOS now targets Debian 13 (trixie), amd64, the Debian kernel, systemd,
APT/dpkg, signed official Debian repositories and Debian Live Build.
No old-base build tools, repository definitions or image artifacts remain in
the active source tree. Prior boot evidence is invalid for the Debian milestone.

Dependency review before migration: old profile sources were referenced only by
old build scripts, the old Makefile targets and their transient builder. No user
application data existed. Those components were moved out of the active tree
rather than overwritten. Portable Rust diagnostics and generic build tools remain.

The old generated workspaces and bootstrap are disposable caches, not inputs to
this project. The project does not depend on them. No target disks were touched.
