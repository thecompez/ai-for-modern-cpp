# Persistence And Database Engineering

Normative rule family: DB-001–DB-010 in [ARCHITECTURE.md](../policy/ARCHITECTURE.md).

Apply [CST-004/005/009/012](CONSTRAINTS_AND_RESOURCES.md) to persistent cardinality.
Do not enforce unsupported lifetime count or revision ceilings in triggers,
constraints or stored procedures. Preserve independent integrity checks;
use complete scoped traversal and verified schema evolution. Distinguish a
page size or overflow witness from permanent admission failure.

## Discovery before implementation

Identify the authoritative data owner, logical model, actual storage engine,
existing mapping, composition root, migration history, and all SQL consumers
(including tests, database functions and deployment scripts). Prefer existing
repository and unit-of-work contracts. Do not infer a need for a new ORM.

## Logical and physical naming (DB-001, DB-002, DB-003, DB-006)

Connection endpoint/driver/database/role and secrets belong to trusted
deployment configuration; secrets must not be checked in. Domain and application
interfaces express business operations and typed values, not physical tables.
A versioned dictionary owns stable logical entity/field IDs and physical names.
A naming policy can supply deterministic defaults with explicit overrides;
validate unknown or duplicate keys, collisions, engine length/encoding limits
and reserved namespaces. Bind a validated immutable mapping to the composition
root or unit of work; do not accept names from ordinary requests. Existing
schema evolution requires explicit migrations, not a configuration-only rename.

## SQL composition (DB-004, DB-005)

Use real generic constraints and strong value types where they prevent misuse.
A small typed identifier registry and explicit trusted SQL templates may be
better than a general query DSL. Bind data with native prepared/parameterized
execution. Identifier interpolation must be restricted to validated mappings
and correctly escaped/quoted for the engine. Do not use blind replacement over
SQL text or interpolate values into executable SQL. Keep native complex queries
visible at the adapter, and map results with typed failure semantics.

## Migration and invariants (DB-007, DB-008)

Version DDL, data transformations, and physical-layout mappings together.
Applied historical scripts remain immutable. If legacy scripts must be rendered
for alternate fresh deployments, pin their exact source version and use
explicit reviewed naming sites; preserve literals, trigger dispatch, constraints,
functions and all transaction boundaries. A migration path for existing data
requires its own review, backup/recovery plan and verification. Preserve
authoritative database constraints as independent enforcement, and use shared
transaction ownership for related changes. Unknown commit is not safe to retry
without reconciliation.

## Trust and qualification (DB-009, DB-010)

Check actual target, role, privileges, schema and migration compatibility before
writing. A service alias is not proof of the connected database. Keep
qualification separate from production, with least privilege, explicit approval,
and safe search paths. Test invalid config, reserved names, collisions, injection,
wrong targets, mapped queries, alternate schema/table deployments and all
affected rollback/replay/invariant paths. A successful build or offline render
is not a live migration proof; report precise evidence and blockers.
