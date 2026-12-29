# 6.1 API, package, and release

Part of [Phase 6 — Release](../README.md).

[Plan entry](../../../README.md) · [Geometry index](../../../Geometry-epics.md) · [Evidence](../../../Implementation-evidence.md)

The epic goals, scope, and cross-phase notes remain in the linked indexes.

## Task cards

### E12-T06 — Automate tagged releases

**Depends on:** E10-T05, E11-T08–T10, E12-T03–T05, E12-T07–T08.  
**Test evidence:** A release-candidate tag in the test repository or a release workflow dry run.  
**Accept:** A tag builds, tests, and attaches each approved package. CHANGELOG.md has one entry per release. A failed gate blocks publication.

### E12-T07 — Write user and maintainer guides

**Depends on:** E10-T06, E11.  
**Test evidence:** Follow install, CLI, GUI, Python, and C++ examples from a clean environment.  
**Accept:** The guide explains installation, options, tiers, result evidence, and the limits of OBJ and OFF exports. CONTRIBUTING.md and SECURITY.md exist. The README has no duplicate sections or stale DirectionalReMesher name.

### E12-T08 — Make tutorials work from a clean checkout

**Depends on:** E12-T04–T05.  
**Test evidence:** Build all tutorials from a clean checkout and run each tutorial that needs no GUI.  
**Accept:** Every referenced input exists in the checkout or follows a pinned, licensed fetch step. Every tutorial builds from a clean checkout.
