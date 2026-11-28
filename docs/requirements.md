# Requirements and operational decisions

## Functional requirements

1. Accept a payment only when the payer is authenticated, both accounts have valid syntax, the amount is within a configured limit, the currency is supported, and screening is clear.
2. Treat a repeated idempotency key as a duplicate after a successful acceptance.
3. Hold unclear screening outcomes for review rather than accepting or silently rejecting them.
4. Emit an audit event for every outcome without writing full account identifiers.

## Non-functional requirements

1. Make decision logic deterministic and independent from transport or storage adapters.
2. Make validation behaviour executable through automated tests.
3. Support repeatable Linux builds through CMake, CTest, Docker, and GitHub Actions.

## Deliberate scope

This is a host-side portfolio implementation. It does not connect to a bank, persist data, replace an AML system, or claim production compliance. Those boundaries are documented so the example demonstrates engineering judgment without misrepresenting its scope.
