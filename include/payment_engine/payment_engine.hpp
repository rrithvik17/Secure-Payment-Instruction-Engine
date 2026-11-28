#pragma once

#include <cstdint>
#include <string>
#include <string_view>
#include <unordered_set>

namespace payments {

enum class Decision { Accepted, Rejected, Duplicate, HeldForReview };

struct PaymentInstruction {
  std::string idempotency_key;
  std::string payer_account;
  std::string payee_account;
  std::string currency;
  std::int64_t amount_minor{};
  bool sanctions_screening_clear{};
  bool payer_authenticated{};
};

struct Result {
  Decision decision{};
  std::string reason;
  std::string audit_event;
};

class PaymentEngine {
 public:
  Result process(const PaymentInstruction& instruction);

 private:
  std::unordered_set<std::string> processed_keys_;
  static bool has_valid_account(std::string_view account);
  static std::string mask_account(std::string_view account);
  static Result reject(std::string reason, std::string audit_event);
};

std::string to_string(Decision decision);

}  // namespace payments
