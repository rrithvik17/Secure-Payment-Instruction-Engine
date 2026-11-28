#include "payment_engine/payment_engine.hpp"

#include <algorithm>
#include <cctype>
#include <sstream>

namespace payments {
namespace {
constexpr std::int64_t kMaximumAmountMinor = 10'000'000'00;

bool is_allowed_currency(std::string_view currency) {
  return currency == "SEK" || currency == "EUR";
}
}  // namespace

Result PaymentEngine::reject(std::string reason, std::string audit_event) {
  return {Decision::Rejected, std::move(reason), std::move(audit_event)};
}

bool PaymentEngine::has_valid_account(std::string_view account) {
  return account.size() >= 8 && account.size() <= 34 &&
         std::all_of(account.begin(), account.end(), [](unsigned char value) {
           return std::isalnum(value) != 0;
         });
}

std::string PaymentEngine::mask_account(std::string_view account) {
  if (account.size() <= 4) return "****";
  return "****" + std::string(account.substr(account.size() - 4));
}

Result PaymentEngine::process(const PaymentInstruction& instruction) {
  if (instruction.idempotency_key.empty()) {
    return reject("A stable idempotency key is required", "payment.rejected.missing_idempotency_key");
  }
  if (!instruction.payer_authenticated) {
    return reject("Payer authentication is required", "payment.rejected.authentication");
  }
  if (!has_valid_account(instruction.payer_account) || !has_valid_account(instruction.payee_account)) {
    return reject("Payment accounts must be 8 to 34 alphanumeric characters", "payment.rejected.invalid_account");
  }
  if (instruction.payer_account == instruction.payee_account) {
    return reject("Payer and payee accounts must differ", "payment.rejected.same_account");
  }
  if (instruction.amount_minor <= 0 || instruction.amount_minor > kMaximumAmountMinor) {
    return reject("Payment amount is outside the permitted range", "payment.rejected.amount_limit");
  }
  if (!is_allowed_currency(instruction.currency)) {
    return reject("Currency is not supported", "payment.rejected.currency");
  }
  if (!instruction.sanctions_screening_clear) {
    return {Decision::HeldForReview, "Screening requires manual review", "payment.held.screening"};
  }
  if (!processed_keys_.insert(instruction.idempotency_key).second) {
    return {Decision::Duplicate, "A payment with this idempotency key was already accepted", "payment.duplicate"};
  }

  std::ostringstream event;
  event << "payment.accepted payer=" << mask_account(instruction.payer_account)
        << " payee=" << mask_account(instruction.payee_account)
        << " currency=" << instruction.currency
        << " amount_minor=" << instruction.amount_minor;
  return {Decision::Accepted, "Payment instruction accepted", event.str()};
}

std::string to_string(Decision decision) {
  switch (decision) {
    case Decision::Accepted: return "accepted";
    case Decision::Rejected: return "rejected";
    case Decision::Duplicate: return "duplicate";
    case Decision::HeldForReview: return "held_for_review";
  }
  return "unknown";
}

}  // namespace payments
