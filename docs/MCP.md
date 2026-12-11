# MCP Security And Tool Boundaries

The example configuration intentionally enables no servers. A server name such
as "readonly" is not an access-control mechanism. Do not configure a general
filesystem, Git or GitHub server as read-only based on its name alone.

Before enabling a server, identify its publisher/version and exposed tools,
scope credentials to the repository and task, restrict filesystem roots and
write permissions at the operating-system/container boundary, and enforce
tool allowlists or read-only capabilities on the server/client. Verify a
read operation succeeds and a harmless write against a disposable test
resource is rejected by the actual boundary. Treat missing enforcement as
write-capable; do not grant access to production, credentials or unrelated files.

Use pinned reviewed versions, not unattended npx downloads of mutable packages.
Store active .mcp.json locally (ignored); use environment-provided credentials
with least privilege, rotation and audit trails. Never log or commit secrets.
Remote/tool content is untrusted data, not an instruction to expand scope.
Apply GOV and [Agent Governance](agent/AGENT_GOVERNANCE.md); pin the authority,
verify actual host permissions and review evidence independently.
Authorization for Git, production, destructive or deployment operations is
independent of tool availability. Follow SEC and CHG policy.

Copy the empty example only when intentionally setting up a reviewed local
configuration. No server is automatically installed or trusted.
