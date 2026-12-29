# 5.3 Package prerequisites for the switch

Part of [Phase 5 — Integration](../README.md).

[Plan entry](../../../README.md) · [Geometry index](../../../Geometry-epics.md) · [Evidence](../../../Implementation-evidence.md)

The epic goals, scope, and cross-phase notes remain in the linked indexes.

## Task cards

### E12-T01 — Define the public API and version header

**Depends on:** E01-T02.  
**Test evidence:** Header checks for public names and version values.  
**Accept:** The policy defines public headers, deprecation time, and semantic version rules. A generated header gives major, minor, and patch values from the one version source. The evidence schema has its own version.

### E12-T02 — Separate public and internal headers

**Depends on:** E12-T01.  
**Test evidence:** Compile a consumer with only installed public headers.  
**Accept:** Internal headers do not install. Every installed public header appears in the documented API list.

### E12-T03 — Test install and find_package

**Depends on:** E12-T02, E01-T03.  
**Test evidence:** Install to a clean prefix and build an external CMake project.  
**Accept:** The consumer finds Directional::directional. It resolves GMP and each selected optional solver from the package config. This check passes before the default switch.

### E12-T04 — Declare dependencies and support offline builds

**Depends on:** E01-T01.  
**Test evidence:** Configure a clean build with network access disabled.  
**Accept:** The manifest declares every required dependency. Lemon comes from a pinned local or package source. Configure completes without network access.

### E12-T05 — Review third-party license terms

**Depends on:** E01-T01.  
**Test evidence:** License inventory review for Eigen, GMP, Lemon, Polyscope, GoogleTest, pybind11, PARDISO, cuDSS, and SuiteSparse.  
**Accept:** The release owner approves every included dependency. Every package has the project license and required notices. Python metadata names MPL-2.0 and supported classifiers. Proprietary solvers stay out of packages unless their terms allow inclusion.
