#pragma once

#include <string>

// SHELFos helpers: turn one Shelf base URL + OPDS Basic credentials into the
// OPDS catalog URL and KOSync base URL CrossPoint already understands.
namespace ShelfConfig {

inline constexpr const char* kOpdsServerName = "Shelf";
inline constexpr const char* kOpdsPath = "/api/v1/opds";

// Strip trailing slashes and a trailing /api/v1/opds so pasting either the
// Shelf root or the OPDS catalog URL both work.
std::string normalizeBaseUrl(std::string url);

// OPDS catalog root CrossPoint's browser expects (…/api/v1/opds).
std::string opdsCatalogUrl(const std::string& baseUrl);

}  // namespace ShelfConfig
