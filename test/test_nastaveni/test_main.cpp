#include <Nastaveni.h>
#include <unity.h>

void setUp() {}
void tearDown() {}

static std::string nahrad(std::string text, const std::string &co, const std::string &cim) {
  const size_t i = text.find(co);
  TEST_ASSERT_TRUE(i != std::string::npos);
  return text.replace(i, co.size(), cim);
}

static void test_ulozeni_a_nacteni_zachova_obsah() {
  Nastaveni a;
  a.casovacMin = 12;
  a.sady[0].jmeno = "Žofie \"Žofka\" <b>";
  a.sady[1].pocet = 3;
  a.sady[1].kusy[4].emoji = "👨‍👩‍👧";
  Nastaveni b;
  TEST_ASSERT_TRUE(b.zJson(a.doJson()));
  TEST_ASSERT_EQUAL_STRING(a.doJson().c_str(), b.doJson().c_str());
  TEST_ASSERT_EQUAL_UINT32(a.verze(), b.verze());
  TEST_ASSERT_TRUE(b.verze() != Nastaveni().verze());
}

static void test_cisla_mimo_rozsah_se_oriznou() {
  Nastaveni n;
  TEST_ASSERT_TRUE(n.zJson(nahrad(n.doJson(), "\"casovacMin\":5", "\"casovacMin\":999")));
  TEST_ASSERT_EQUAL(60, n.casovacMin);
  TEST_ASSERT_TRUE(n.zJson(nahrad(n.doJson(), "\"casovacMin\":60", "\"casovacMin\":-1")));
  TEST_ASSERT_EQUAL(1, n.casovacMin);
  TEST_ASSERT_TRUE(n.zJson(nahrad(n.doJson(), "\"pocet\":5", "\"pocet\":0")));
  TEST_ASSERT_EQUAL(1, n.sady[0].pocet);
  TEST_ASSERT_TRUE(n.zJson(nahrad(n.doJson(), "\"pocet\":5", "\"pocet\":7")));
  TEST_ASSERT_EQUAL(5, n.sady[1].pocet);
}

static void test_texty_se_oriznou_na_cele_znaky() {
  Nastaveni n;
  std::string dlouhe;
  for (int i = 0; i < 30; i++) dlouhe += "ř";
  TEST_ASSERT_TRUE(n.zJson(nahrad(n.doJson(), "Dítě 1", "  " + dlouhe)));
  TEST_ASSERT_EQUAL_STRING(dlouhe.substr(0, 40).c_str(), n.sady[0].jmeno.c_str());
  TEST_ASSERT_TRUE(n.zJson(nahrad(n.doJson(), "Dítě 2", "   ")));
  TEST_ASSERT_EQUAL_STRING("Dítě 2", n.sady[1].jmeno.c_str());
}

static void test_neplatny_json_nic_nezmeni() {
  Nastaveni n;
  n.casovacMin = 9;
  const std::string pred = n.doJson();
  TEST_ASSERT_FALSE(n.zJson(""));
  TEST_ASSERT_FALSE(n.zJson("{}"));
  TEST_ASSERT_FALSE(n.zJson("{\"casovacMin\":5,\"sady\":[]}"));
  TEST_ASSERT_FALSE(n.zJson(nahrad(pred, "\"casovacMin\":9", "\"casovacMin\":\"x\"")));
  TEST_ASSERT_FALSE(n.zJson(nahrad(pred, "#5aa9ff", "red;x:y")));
  TEST_ASSERT_FALSE(n.zJson(nahrad(pred, "\"Šála\"", "null")));
  TEST_ASSERT_EQUAL_STRING(pred.c_str(), n.doJson().c_str());
}

int main() {
  UNITY_BEGIN();
  RUN_TEST(test_ulozeni_a_nacteni_zachova_obsah);
  RUN_TEST(test_cisla_mimo_rozsah_se_oriznou);
  RUN_TEST(test_texty_se_oriznou_na_cele_znaky);
  RUN_TEST(test_neplatny_json_nic_nezmeni);
  return UNITY_END();
}
