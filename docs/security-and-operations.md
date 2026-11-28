# Security and operations notes

- Keep full account identifiers out of logs and diagnostics. The engine emits only the final four characters in its acceptance audit event.
- Reject malformed and unauthenticated requests before any acceptance state changes.
- Use idempotency keys to avoid accepting the same instruction twice after retries.
- Hold unclear screening results for a human workflow rather than guessing an outcome.
- Run the CMake and CTest suite on every pull request. The Docker build verifies that the service can be built in a clean Linux environment.
- A production service would add encrypted persistence, access control, secret management, monitoring, incident procedures, and formal security review.
