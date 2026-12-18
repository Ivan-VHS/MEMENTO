# Security Policy

## Scope

This policy covers the current `main` branch and published release tags of MEMENTO, including RIFT records, local persistence, revision checks, import/export, recovery and repository automation. Experimental interfaces are not presumed production-supported.

## Reporting a vulnerability

Do not publish private memos, tasks, alerts, credentials, personal data, exploit details or weaponizable proof-of-concept material in a public issue or pull request.

Use GitHub private vulnerability reporting for this repository when it is enabled. If unavailable, contact the repository maintainer through a private GitHub channel with the affected commit, component, platform, concise reproduction steps, impact and sanitized evidence. Never attach real user records, database contents or live secrets.

## Data and remediation principles

- Treat user records and imported snapshots as private data.
- Preserve revision checks, local ownership and recovery guarantees.
- Report suspected unauthorized access, data corruption, incorrect deletion or recovery failure with sanitized fixtures.
- Security fixes must not silently discard valid records or weaken integrity checks.

## Response and disclosure

Reports are triaged for reproducibility, scope, affected versions and impact. No response-time SLA or long-term-support commitment is implied. Coordinate public disclosure after a fix or mitigation is available.
