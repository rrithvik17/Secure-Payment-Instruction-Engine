#include "payment_engine/payment_engine.hpp"

#include <iostream>

int main() {
  payments::PaymentEngine engine;
  const payments::PaymentInstruction instruction{
      "demo-payment-001", "SE3550000000054910000003", "SE3550000000054910000999", "SEK", 12500, true, true};
  const auto result = engine.process(instruction);
  std::cout << "decision=" << payments::to_string(result.decision) << '\n'
            << "reason=" << result.reason << '\n'
            << "audit=" << result.audit_event << '\n';
  return result.decision == payments::Decision::Accepted ? 0 : 1;
}
