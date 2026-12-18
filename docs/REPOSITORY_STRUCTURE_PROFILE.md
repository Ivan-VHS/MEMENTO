# Repository Structure Profile — MEMENTO

**Normative reference:** [Ivan-VHS Repository Structure Standard](https://github.com/Ivan-VHS/DAK/blob/main/docs/REPOSITORY_STRUCTURE_STANDARD.md).

This profile describes MEMENTO's current product structure. It maps existing canonical paths and does not create planned or placeholder directories.

## Canonical layout

| Concern | Existing canonical location | Responsibility |
|---|---|---|
| Project identity | README*.md, LICENSE and project entry documents | Product scope, supported usage and contribution guidance |
| Product and architecture | PRODUCT_SYSTEM.md, docs/ | Product boundaries, technical architecture, usage and design decisions |
| Native implementation | native/ | Native implementation components and interfaces |
| Applications | apps/ | Launchable product applications and user entrypoints |
| Rift domain | rift/ | Domain-specific implementation; its public boundary must be documented before relocation |
| Build | CMakeLists.txt and existing build metadata | Native target composition and project configuration |
| Verification | tests/, examples/ | Tests, fixtures and executable examples |
| Design resources | design-system/, assets/ | Design tokens, UI resources and licensed assets |
| External integration | integrations/, federation/ | Adapter and cross-project boundaries |
| Reproducible tooling | tools/ and existing scripts/ | Maintenance, validation and developer tools |
| Documentation | docs/ and localized root guides | Architecture, usage, project status and technical notes |
| GitHub automation | .github/workflows/ | Build, tests, policy, security and release workflows |

## Change rules

- Keep apps/, native/ and rift/ as distinct domains until their actual dependency graph proves a consolidation is safe.
- Do not introduce a generic src/ folder just to match a template.
- Preserve the root CMake entrypoint and its referenced paths.
- Tests and examples remain discoverable by the existing build/test system.
- Design tokens and visual assets remain separate from runtime implementation.
- Keep localized README/guide files at their current paths unless all links and publishing consumers can be migrated together.
