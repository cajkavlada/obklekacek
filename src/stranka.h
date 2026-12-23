#pragma once

// Aplikace pro mobil, vzhled podle varianty A z issue #9.
// Texty z nastavení se vkládají jen přes textContent a value, takže se nemůžou stát HTML.
constexpr char STRANKA[] = R"html(<!DOCTYPE html>
<html lang="cs">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<meta name="theme-color" content="#0f1115">
<title>Oblékáček</title>
<style>
  :root { --bg: #0f1115; --panel: #181b22; --panel2: #20242d; --line: #2b303b;
          --text: #e9ecf1; --muted: #8b93a3; --accent: #4cc38a; }
  * { box-sizing: border-box; }
  body { margin: 0 auto; max-width: 560px; padding: 16px; background: var(--bg); color: var(--text);
         font: 16px/1.4 system-ui, -apple-system, "Segoe UI", Roboto, sans-serif; }
  button { font: inherit; color: inherit; border: 0; background: none; cursor: pointer;
           -webkit-tap-highlight-color: transparent; }
  button:focus-visible { outline: 3px solid var(--text); outline-offset: 2px; }
  header { display: flex; align-items: center; justify-content: space-between; margin-bottom: 16px; }
  .ozubene { width: 44px; height: 44px; border-radius: 12px; background: var(--panel); font-size: 20px; }
  h1 { margin: 0; font-size: 20px; }
  #stav { margin: 0; font-size: 13px; color: var(--muted); font-variant-numeric: tabular-nums; }
  #sady { display: grid; grid-template-columns: repeat(2, minmax(0, 1fr)); gap: 12px; }
  section { background: var(--panel); border-radius: 18px; padding: 12px; border-top: 4px solid var(--c); }
  h2 { margin: 0 0 2px; font-size: 17px; overflow-wrap: anywhere; }
  .pocet { margin: 0 0 10px; font-size: 13px; color: var(--muted); }
  .puk { display: flex; flex-direction: column; align-items: center; justify-content: center; width: 100%;
         max-width: 120px; aspect-ratio: 1; margin: 0 auto 10px; padding: 6px; border-radius: 50%;
         background: var(--panel2); border: 2px solid var(--line); transition: .15s; }
  .puk span { max-width: 100%; overflow: hidden; text-overflow: ellipsis; white-space: nowrap; }
  .emoji { font-size: 34px; filter: grayscale(1); opacity: .55; }
  .nazev { font-size: 12px; color: var(--muted); }
  .puk[aria-pressed="true"] { background: var(--c); border-color: var(--c); box-shadow: 0 0 22px var(--c); }
  .puk[aria-pressed="true"] .emoji { filter: none; opacity: 1; }
  .puk[aria-pressed="true"] .nazev { color: #111; font-weight: 700; }
  .akce { display: flex; flex-wrap: wrap; gap: 8px; }
  section .akce { justify-content: center; }
  footer { margin-top: 14px; }
  .akce button { padding: 12px 14px; border: 1px solid var(--panel2); border-radius: 12px; background: var(--panel2);
                 font-weight: 600; font-size: 14px; }
  section .akce button { padding: 10px; font-size: 12px; }
  .akce button.obrys { background: none; border-color: var(--line); }
  .hlavni { background: var(--accent) !important; color: #08140e; }
  dialog { width: 100%; max-width: 560px; max-height: 88vh; margin: auto auto 0; padding: 18px 16px 24px; overflow: auto;
           border: 0; border-radius: 20px 20px 0 0; background: var(--panel); color: var(--text); }
  dialog::backdrop { background: #0009; }
  dialog h2 { font-size: 20px; }
  fieldset { margin: 18px 0 0; padding: 0; border: 0; min-width: 0; }
  legend { padding: 0; font-size: 14px; color: var(--muted); }
  .pole { display: flex; align-items: center; justify-content: space-between; gap: 10px; padding: 10px 0;
          border-bottom: 1px solid var(--line); }
  input, select { min-width: 0; padding: 9px 10px; border: 1px solid var(--line); border-radius: 10px;
                  background: var(--panel2); color: var(--text); font: inherit; }
  .pole input[type="text"] { width: 60%; }
  .pole input[type="number"], .pole select { width: 84px; }
  .kus { display: flex; gap: 8px; margin-top: 8px; }
  .kus input:first-child { width: 60px; text-align: center; }
  .kus input:last-child { flex: 1; }
  .kus[hidden] { display: none; }
  #chyba { margin: 14px 0 0; color: #ff9d8a; }
  #chyba:empty { display: none; }
  dialog .akce { margin-top: 18px; }
  .slavi { animation: puls .5s ease-in-out 3; }
  @keyframes puls { 50% { filter: brightness(1.4); transform: scale(1.03); } }
  @media (prefers-reduced-motion: reduce) { .slavi { animation: none; } }
  .nedostupny { opacity: .4; pointer-events: none; }
  #zprava { position: fixed; top: 12px; left: 50%; transform: translateX(-50%); padding: 10px 16px;
            border-radius: 999px; background: var(--accent); color: #08140e; font-weight: 700; white-space: nowrap; }
  #zprava:empty { display: none; }
</style>
</head>
<body>
<div id="zprava" role="status"></div>
<header>
  <div>
    <h1>Oblékáček</h1>
    <p id="stav">Načítám…</p>
  </div>
  <button class="ozubene" id="otevri" aria-label="Nastavení">⚙️</button>
</header>
<div id="obsah" class="nedostupny">
  <main id="sady"></main>
  <footer class="akce">
    <button data-akce="/zhasnout">Zhasnout vše</button>
    <button data-akce="/oslava">🎉 Oslava</button>
  </footer>
</div>
<dialog id="nastaveni" aria-labelledby="nadpis">
  <form id="formular">
    <h2 id="nadpis">Nastavení</h2>
    <label class="pole"><span>Zhasnout po (min)</span>
      <input id="casovac" type="number" min="1" max="60" required inputmode="numeric"></label>
    <div id="nastaveniSad"></div>
    <p id="chyba" role="alert"></p>
    <div class="akce">
      <button class="hlavni">Uložit</button>
      <button type="button" class="obrys" id="zrus">Zrušit</button>
    </div>
  </form>
</dialog>
<script>
  const $ = id => document.getElementById(id);
  let nastaveni = null;
  let verzeNastaveni = null;
  let konecOdpoctu = 0;  // čas v prohlížeči, kdy panel zhasne; 0 = nic nesvítí
  let spojeno = false;
  let poradi = 0;
  const minulaOslava = {};

  function prvek(znacka, trida, text) {
    const e = document.createElement(znacka);
    if (trida) e.className = trida;
    if (text !== undefined) e.textContent = text;
    return e;
  }

  function akce(text, adresa, trida) {
    const e = prvek('button', trida, text);
    e.dataset.akce = adresa;
    return e;
  }

  function postav() {
    $('sady').replaceChildren(...nastaveni.sady.map(sada => {
      const sloupec = prvek('section');
      sloupec.id = 'sada-' + sada.id;
      sloupec.style.setProperty('--c', sada.barva);
      sloupec.append(prvek('h2', '', sada.jmeno), prvek('p', 'pocet'));
      sada.puky.slice(0, sada.pocet).forEach((kus, i) => {
        const puk = akce('', `/puk/${sada.id}/${i + 1}/toggle`, 'puk');
        puk.append(prvek('span', 'emoji', kus.emoji), prvek('span', 'nazev', kus.nazev));
        sloupec.append(puk);
      });
      const radek = prvek('div', 'akce');
      radek.append(akce('Vše ✓', `/sada/${sada.id}/vse`), akce('Vynulovat', `/sada/${sada.id}/vynulovat`, 'obrys'));
      sloupec.append(radek);
      return sloupec;
    }));
  }

  function ukazZpravu(text) {
    $('zprava').textContent = text;
    clearTimeout(ukazZpravu.casovac);
    ukazZpravu.casovac = setTimeout(() => $('zprava').textContent = '', 2500);
  }

  function rozblikej(e) {
    e.classList.remove('slavi');
    void e.offsetWidth;  // spustí animaci znovu
    e.classList.add('slavi');
  }

  function vykresli(stav) {
    let velka = false;
    stav.sady.forEach(sada => {
      const sloupec = $('sada-' + sada.id);
      const puky = sloupec.querySelectorAll('.puk');
      puky.forEach((puk, i) => puk.setAttribute('aria-pressed', sada.puky[i].splneno));
      const hotovo = sada.puky.filter(puk => puk.splneno).length;
      sloupec.querySelector('.pocet').textContent = `${hotovo} / ${sada.puky.length} hotovo`;

      if (sada.oslava !== 'zadna' && sada.oslava !== minulaOslava[sada.id]) {
        rozblikej(sloupec);
        if (sada.oslava === 'velka') velka = true;
        else ukazZpravu(`🎉 ${nastaveni.sady.find(s => s.id === sada.id).jmeno}: hotovo!`);
      }
      minulaOslava[sada.id] = sada.oslava;
    });
    if (velka) ukazZpravu('🎉 Velká oslava!');
    konecOdpoctu = stav.zbyvaS ? Date.now() + stav.zbyvaS * 1000 : 0;
  }

  function vykresliOdpocet() {
    if (!spojeno) return;
    const s = Math.max(0, Math.round((konecOdpoctu - Date.now()) / 1000));
    $('stav').textContent = konecOdpoctu
      ? `Zhasne za ${Math.floor(s / 60)}:${String(s % 60).padStart(2, '0')}` : 'Vše zhasnuto';
  }

  async function zavolej(adresa, metoda = 'GET', data) {
    const odpoved = await fetch(adresa, {
      method: metoda, cache: 'no-store', signal: AbortSignal.timeout(5000),
      ...(data && { headers: { 'Content-Type': 'application/json' }, body: JSON.stringify(data) }),
    });
    if (!odpoved.ok) throw new Error(odpoved.status);
    return odpoved.json();
  }

  async function nactiStav(adresa, metoda) {
    const moje = ++poradi;
    try {
      const stav = await zavolej(adresa, metoda);
      if (stav.nastaveni !== verzeNastaveni) {  // poprvé, nebo ho někdo změnil jinde
        nastaveni = await zavolej('/nastaveni');
        postav();
        verzeNastaveni = stav.nastaveni;
      }
      if (moje !== poradi) return;  // mezitím odešel novější dotaz
      spojeno = true;
      vykresli(stav);
      vykresliOdpocet();
    } catch {
      if (moje !== poradi) return;
      spojeno = false;
      $('stav').textContent = 'Panel neodpovídá, zkouším to znovu…';
    }
    $('obsah').classList.toggle('nedostupny', !spojeno);
  }

  async function obnovuj() {
    await nactiStav('/status');
    setTimeout(obnovuj, 2000);
  }

  function vstup(popis, hodnota, max) {
    const e = prvek('input');
    e.type = 'text';
    e.value = hodnota;
    e.maxLength = max;
    e.setAttribute('aria-label', popis);
    return e;
  }

  function pole(popis, ovladac) {
    const e = prvek('label', 'pole');
    e.append(prvek('span', '', popis), ovladac);
    return e;
  }

  function otevriNastaveni() {
    $('chyba').textContent = '';
    $('casovac').value = nastaveni.casovacMin;
    $('nastaveniSad').replaceChildren(...nastaveni.sady.map((sada, s) => {
      const skupina = prvek('fieldset');
      const pocet = prvek('select');
      sada.puky.forEach((_, i) => pocet.append(new Option(i + 1, i + 1, false, i + 1 === sada.pocet)));
      const kusy = sada.puky.map((kus, i) => {
        const radek = prvek('div', 'kus');
        radek.append(vstup(`Emoji, kus ${i + 1}`, kus.emoji, 16), vstup(`Název, kus ${i + 1}`, kus.nazev, 16));
        return radek;
      });
      const ukazKusy = () => kusy.forEach((radek, i) => radek.hidden = i >= pocet.value);
      pocet.addEventListener('change', ukazKusy);
      ukazKusy();
      skupina.append(prvek('legend', '', `Sada ${s + 1}`), pole('Jméno', vstup('Jméno', sada.jmeno, 20)),
        pole('Počet puků', pocet), ...kusy);
      return skupina;
    }));
    $('nastaveni').showModal();
  }

  async function ulozNastaveni() {
    const nove = {
      casovacMin: Number($('casovac').value),
      sady: [...$('nastaveniSad').children].map((skupina, s) => ({
        jmeno: skupina.querySelector('input').value,
        barva: nastaveni.sady[s].barva,
        pocet: Number(skupina.querySelector('select').value),
        puky: [...skupina.querySelectorAll('.kus')].map(radek => {
          const [emoji, nazev] = radek.querySelectorAll('input');
          return { emoji: emoji.value, nazev: nazev.value };
        }),
      })),
    };
    try {
      await zavolej('/nastaveni', 'POST', nove);
    } catch {
      $('chyba').textContent = 'Nastavení se nepodařilo uložit. Zkus to znovu.';
      return;
    }
    $('nastaveni').close();
    ukazZpravu('Uloženo');
    nactiStav('/status');
  }

  $('otevri').addEventListener('click', () => { if (nastaveni) otevriNastaveni(); });
  $('zrus').addEventListener('click', () => $('nastaveni').close());
  $('formular').addEventListener('submit', udalost => {
    udalost.preventDefault();
    ulozNastaveni();
  });

  document.addEventListener('click', udalost => {
    const tlacitko = udalost.target.closest('[data-akce]');
    if (tlacitko) nactiStav(tlacitko.dataset.akce, 'POST');
  });

  setInterval(vykresliOdpocet, 1000);
  obnovuj();
</script>
</body>
</html>
)html";
