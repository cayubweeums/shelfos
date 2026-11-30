#include <gtest/gtest.h>

#include "ShelfConfig.h"

TEST(ShelfConfig, NormalizeStripsTrailingSlashAndOpdsPath) {
  EXPECT_EQ(ShelfConfig::normalizeBaseUrl("https://shelf.example/"), "https://shelf.example");
  EXPECT_EQ(ShelfConfig::normalizeBaseUrl("https://shelf.example/api/v1/opds"), "https://shelf.example");
  EXPECT_EQ(ShelfConfig::normalizeBaseUrl("https://shelf.example/api/v1/opds/"), "https://shelf.example");
}

TEST(ShelfConfig, NormalizeAddsHttpWhenMissing) {
  EXPECT_EQ(ShelfConfig::normalizeBaseUrl("192.168.1.10:8080"), "http://192.168.1.10:8080");
}

TEST(ShelfConfig, OpdsCatalogUrlAppendsPath) {
  EXPECT_EQ(ShelfConfig::opdsCatalogUrl("https://shelf.example"), "https://shelf.example/api/v1/opds");
  EXPECT_EQ(ShelfConfig::opdsCatalogUrl("https://shelf.example/api/v1/opds"),
            "https://shelf.example/api/v1/opds");
}

TEST(ShelfConfig, EmptyStaysEmpty) {
  EXPECT_EQ(ShelfConfig::normalizeBaseUrl(""), "");
  EXPECT_EQ(ShelfConfig::opdsCatalogUrl(""), "");
  EXPECT_EQ(ShelfConfig::opdsCatalogUrl("   "), "");
}
