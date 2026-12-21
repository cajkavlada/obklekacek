#include <Tlacitko.h>
#include <unity.h>

void setUp() {}
void tearDown() {}

// Drží kontakt v daném stavu od času `od` do `kam` a vrátí počet hlášených stisků.
static int drz(Tlacitko &t, bool sepnuto, uint32_t od, uint32_t kam) {
  int stisku = 0;
  for (uint32_t ms = od; ms != kam; ms++) {
    stisku += t.aktualizuj(sepnuto, ms);
  }
  return stisku;
}

static void test_drzeni_je_jeden_stisk() {
  Tlacitko t;
  TEST_ASSERT_EQUAL(0, drz(t, false, 0, 100));
  TEST_ASSERT_EQUAL(1, drz(t, true, 100, 5000));
  TEST_ASSERT_EQUAL(0, drz(t, false, 5000, 5100));
}

static void test_zakmity_pri_stisku_i_pusteni_nepridaji_stisk() {
  Tlacitko t;
  int stisku = drz(t, false, 0, 100);
  for (uint32_t ms = 100; ms < 110; ms++) stisku += t.aktualizuj(ms % 2, ms);
  stisku += drz(t, true, 110, 200);
  for (uint32_t ms = 200; ms < 210; ms++) stisku += t.aktualizuj(ms % 2, ms);
  stisku += drz(t, false, 210, 300);
  TEST_ASSERT_EQUAL(1, stisku);
}

static void test_kratke_ruseni_neni_stisk() {
  Tlacitko t;
  TEST_ASSERT_EQUAL(0, drz(t, false, 0, 100));
  TEST_ASSERT_EQUAL(0, drz(t, true, 100, 110));
  TEST_ASSERT_EQUAL(0, drz(t, false, 110, 300));
}

static void test_rychle_mackani_pocita_kazdy_stisk() {
  Tlacitko t;
  int stisku = 0;
  for (uint32_t i = 0; i < 10; i++) {
    stisku += drz(t, true, i * 100, i * 100 + 50);
    stisku += drz(t, false, i * 100 + 50, i * 100 + 100);
  }
  TEST_ASSERT_EQUAL(10, stisku);
}

static void test_preteceni_millis() {
  Tlacitko t;
  const uint32_t start = UINT32_MAX - 10;
  TEST_ASSERT_EQUAL(1, drz(t, true, start, start + 100));
}

int main() {
  UNITY_BEGIN();
  RUN_TEST(test_drzeni_je_jeden_stisk);
  RUN_TEST(test_zakmity_pri_stisku_i_pusteni_nepridaji_stisk);
  RUN_TEST(test_kratke_ruseni_neni_stisk);
  RUN_TEST(test_rychle_mackani_pocita_kazdy_stisk);
  RUN_TEST(test_preteceni_millis);
  return UNITY_END();
}
