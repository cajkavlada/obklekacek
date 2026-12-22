#pragma once

// Aplikace pro mobil, vzhled podle varianty A z issue #9.
// Texty z nastavení se vkládají jen přes textContent, takže se nemůžou stát HTML.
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
  header { margin-bottom: 16px; }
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
  <h1>Oblékáček</h1>
  <p id="stav">Načítám…</p>
</header>
<div id="obsah" class="nedostupny">
  <main id="sady"></main>
  <footer class="akce">
    <button data-akce="/zhasnout">Zhasnout vše</button>
    <button data-akce="/oslava">🎉 Oslava</button>
  </footer>
</div>
<script>
  const $ = id => document.getElementById(id);
  let nastaveni = null;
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
      sada.puky.forEach((kus, i) => {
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

  async function zavolej(adresa, metoda = 'GET') {
    const odpoved = await fetch(adresa, { method: metoda, cache: 'no-store', signal: AbortSignal.timeout(5000) });
    if (!odpoved.ok) throw new Error(odpoved.status);
    return odpoved.json();
  }

  async function nactiStav(adresa, metoda) {
    const moje = ++poradi;
    try {
      if (!nastaveni) {
        nastaveni = await zavolej('/nastaveni');
        postav();
      }
      const stav = await zavolej(adresa, metoda);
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
