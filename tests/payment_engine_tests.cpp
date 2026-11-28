#include "payment_engine/payment_engine.hpp"

#include <cstdlib>
#include <iostream>
#include <string>

namespace {
int failures = 0;

void expect(bool condition, const std::string& description) {
  if (!condition) {
    ++failures;
    std::cerr << "FAILED " << description << '\n';
  }
}

payments::PaymentInstruction valid_instruction() {
  return {"request-001", "SE3550000000054910000003", "SE3550000000054910000999", "SEK", 12500, true, true};
}
}  // namespace

int main() {
  using payments::Decision;

  payments::PaymentEngine engine;
  auto instruction = valid_instruction();
  const auto accepted = engine.process(instruction);
  expect(accepted.decision == Decision::Accepted, "accepts authenticated and screened payment");
  expect(accepted.audit_event.find("0003") != std::string::npos, "keeps a masked audit suffix");
  expect(accepted.audit_event.find("SE3550000000054910000003") == std::string::npos, "does not log full payer account");
  expect(engine.process(instruction).decision == Decision::Duplicate, "rejects duplicate accepted instruction");

  instruction = valid_instruction(); instruction.idempotency_key.clear();
  expect(engine.process(instruction).decision == Decision::Rejected, "requires idempotency key");
  instruction = valid_instruction(); instruction.payer_authenticated = false;
  expect(engine.process(instruction).decision == Decision::Rejected, "requires payer authentication");
  instruction = valid_instruction(); instruction.payer_account = "bad";
  expect(engine.process(instruction).decision == Decision::Rejected, "rejects malformed payer account");
  instruction = valid_instruction(); instruction.payee_account = instruction.payer_account;
  expect(engine.process(instruction).decision == Decision::Rejected, "rejects same payer and payee");
  instruction = valid_instruction(); instruction.amount_minor = 0;
  expect(engine.process(instruction).decision == Decision::Rejected, "rejects zero amount");
  instruction = valid_instruction(); instruction.amount_minor = 10'000'000'01;
  expect(engine.process(instruction).decision == Decision::Rejected, "rejects amount above limit");
  instruction = valid_instruction(); instruction.currency = "USD";
  expect(engine.process(instruction).decision == Decision::Rejected, "rejects unsupported currency");
  instruction = valid_instruction(); instruction.sanctions_screening_clear = false;
  expect(engine.process(instruction).decision == Decision::HeldForReview, "holds unclear screening outcome");

  if (failures == 0) std::cout << "All payment-engine tests passed\n";
  return failures == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
