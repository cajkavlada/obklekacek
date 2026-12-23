#include <Panel.h>
#include <unity.h>

void setUp() {}
void tearDown() {}

constexpr uint8_t A = 0, B = 1, PUKU = 5;
constexpr uint32_t DOBA = 5 * 60 * 1000;

static void splnSadu(Panel &p, uint8_t sada, uint32_t ted) {
  for (uint8_t i = 0; i < PUKU; i++) p.prepni(sada, i, ted);
}

static int svitiCelkem(const Panel &p, uint8_t sada, uint32_t ted) {
  int n = 0;
  for (uint8_t i = 0; i < PUKU; i++) n += p.sviti(sada, i, ted);
  return n;
}

static void test_stisk_prepina_jen_svuj_puk() {
  Panel p(PUKU, DOBA);
  TEST_ASSERT_TRUE(p.prepni(A, 2, 10));
  TEST_ASSERT_TRUE(p.sviti(A, 2, 10));
  TEST_ASSERT_EQUAL(1, svitiCelkem(p, A, 10));
  TEST_ASSERT_EQUAL(0, svitiCelkem(p, B, 10));
  p.prepni(A, 2, 20);
  TEST_ASSERT_EQUAL(0, svitiCelkem(p, A, 20));
}

static void test_neexistujici_puk_se_odmitne() {
  Panel p(PUKU, DOBA);
  TEST_ASSERT_FALSE(p.prepni(A, PUKU, 0));
  TEST_ASSERT_FALSE(p.prepni(2, 0, 0));
}

static void test_oslava_jen_na_splnene_sade() {
  Panel p(PUKU, DOBA);
  p.prepni(B, 0, 0);
  splnSadu(p, A, 1000);
  TEST_ASSERT_TRUE(p.oslava(A) == Panel::Oslava::Sady);
  TEST_ASSERT_TRUE(p.oslava(B) == Panel::Oslava::Zadna);
  for (uint32_t t = 1000; t < 1000 + Panel::OSLAVA_SADY_MS; t += 10) {
    p.aktualizuj(t);
    TEST_ASSERT_EQUAL(1, svitiCelkem(p, B, t));
  }
  p.aktualizuj(1000 + Panel::OSLAVA_SADY_MS);
  TEST_ASSERT_TRUE(p.oslava(A) == Panel::Oslava::Zadna);
  TEST_ASSERT_EQUAL(PUKU, svitiCelkem(p, A, 1000 + Panel::OSLAVA_SADY_MS));
}

static void test_velka_oslava_pri_splneni_obou_sad() {
  Panel p(PUKU, DOBA);
  splnSadu(p, A, 0);
  splnSadu(p, B, 10000);
  TEST_ASSERT_TRUE(p.oslava(A) == Panel::Oslava::Velka);
  TEST_ASSERT_TRUE(p.oslava(B) == Panel::Oslava::Velka);
  const uint32_t konec = 10000 + Panel::VELKA_OSLAVA_MS;
  p.aktualizuj(konec);
  TEST_ASSERT_TRUE(p.oslava(A) == Panel::Oslava::Zadna);
  TEST_ASSERT_EQUAL(PUKU, svitiCelkem(p, A, konec));
  TEST_ASSERT_EQUAL(PUKU, svitiCelkem(p, B, konec));
}

static void test_stisk_behem_oslavy_ji_ukonci() {
  Panel p(PUKU, DOBA);
  splnSadu(p, A, 0);
  splnSadu(p, B, 0);
  p.prepni(A, 0, 500);
  TEST_ASSERT_TRUE(p.oslava(A) == Panel::Oslava::Zadna);
  TEST_ASSERT_TRUE(p.oslava(B) == Panel::Oslava::Zadna);
  TEST_ASSERT_EQUAL(PUKU - 1, svitiCelkem(p, A, 500));
}

static void test_zhasnuti_po_case_a_prodlouzeni_stiskem() {
  Panel p(PUKU, DOBA);
  TEST_ASSERT_EQUAL(0, p.zbyvaMs(0));
  p.prepni(A, 0, 0);
  TEST_ASSERT_EQUAL(DOBA, p.zbyvaMs(0));
  p.prepni(B, 0, DOBA - 1);
  p.aktualizuj(DOBA + 1000);
  TEST_ASSERT_TRUE(p.jeSplneno(A, 0));
  p.aktualizuj(2 * DOBA - 2);
  TEST_ASSERT_TRUE(p.jeSplneno(A, 0));
  p.aktualizuj(2 * DOBA - 1);
  TEST_ASSERT_FALSE(p.jeSplneno(A, 0));
  TEST_ASSERT_FALSE(p.jeSplneno(B, 0));
  TEST_ASSERT_EQUAL(0, p.zbyvaMs(2 * DOBA));
}

static void test_preteceni_millis() {
  Panel p(PUKU, DOBA);
  const uint32_t start = UINT32_MAX - 100;
  p.prepni(A, 0, start);
  p.aktualizuj(start + 1000);
  TEST_ASSERT_TRUE(p.jeSplneno(A, 0));
  p.aktualizuj(start + DOBA);
  TEST_ASSERT_FALSE(p.jeSplneno(A, 0));
}

static void test_akce_z_aplikace() {
  Panel p(PUKU, DOBA);
  TEST_ASSERT_TRUE(p.splnVse(A, 0));
  TEST_ASSERT_TRUE(p.oslava(A) == Panel::Oslava::Sady);
  TEST_ASSERT_EQUAL(DOBA, p.zbyvaMs(0));
  TEST_ASSERT_TRUE(p.splnVse(B, 100));
  TEST_ASSERT_TRUE(p.oslava(A) == Panel::Oslava::Velka);
  TEST_ASSERT_TRUE(p.vynulujSadu(A));
  TEST_ASSERT_EQUAL(0, svitiCelkem(p, A, 200));
  TEST_ASSERT_EQUAL(PUKU, svitiCelkem(p, B, 200));
  p.zhasni();
  TEST_ASSERT_EQUAL(0, svitiCelkem(p, B, 200));
  TEST_ASSERT_EQUAL(0, p.zbyvaMs(200));
  TEST_ASSERT_FALSE(p.splnVse(2, 0));
  TEST_ASSERT_FALSE(p.vynulujSadu(2));
}

static void test_zkusebni_oslava_nemeni_stav() {
  Panel p(PUKU, DOBA);
  p.prepni(A, 1, 0);
  p.spustVelkouOslavu(100);
  TEST_ASSERT_TRUE(p.oslava(B) == Panel::Oslava::Velka);
  const uint32_t konec = 100 + Panel::VELKA_OSLAVA_MS;
  p.aktualizuj(konec);
  TEST_ASSERT_EQUAL(1, svitiCelkem(p, A, konec));
  TEST_ASSERT_EQUAL(0, svitiCelkem(p, B, konec));
}

static void test_mene_puku_v_sade() {
  Panel p(PUKU, DOBA);
  p.prepni(A, 4, 0);
  p.nastavPocetPuku(A, 2);
  TEST_ASSERT_EQUAL(0, svitiCelkem(p, A, 0));
  TEST_ASSERT_EQUAL(0, p.zbyvaMs(0));
  TEST_ASSERT_FALSE(p.prepni(A, 2, 0));
  p.prepni(A, 0, 0);
  p.prepni(A, 1, 0);
  TEST_ASSERT_TRUE(p.oslava(A) == Panel::Oslava::Sady);
}

static void test_zmena_casovace_plati_hned() {
  Panel p(PUKU, DOBA);
  p.prepni(A, 0, 0);
  p.nastavDobuZhasnuti(60000);
  TEST_ASSERT_EQUAL(50000, p.zbyvaMs(10000));
  p.aktualizuj(60000);
  TEST_ASSERT_FALSE(p.jeSplneno(A, 0));
}

int main() {
  UNITY_BEGIN();
  RUN_TEST(test_stisk_prepina_jen_svuj_puk);
  RUN_TEST(test_neexistujici_puk_se_odmitne);
  RUN_TEST(test_oslava_jen_na_splnene_sade);
  RUN_TEST(test_velka_oslava_pri_splneni_obou_sad);
  RUN_TEST(test_stisk_behem_oslavy_ji_ukonci);
  RUN_TEST(test_zhasnuti_po_case_a_prodlouzeni_stiskem);
  RUN_TEST(test_preteceni_millis);
  RUN_TEST(test_akce_z_aplikace);
  RUN_TEST(test_zkusebni_oslava_nemeni_stav);
  RUN_TEST(test_mene_puku_v_sade);
  RUN_TEST(test_zmena_casovace_plati_hned);
  return UNITY_END();
}
