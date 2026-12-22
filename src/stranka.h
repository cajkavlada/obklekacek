#pragma once

constexpr char STRANKA[] = R"html(<!DOCTYPE html>
<html lang="cs">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Oblékáček</title>
<style>
  body { margin: 0; min-height: 100vh; display: flex; flex-direction: column; align-items: center;
         justify-content: center; gap: 24px; background: #14171c; color: #eef1f5; font-family: system-ui, sans-serif; }
  h1 { margin: 0; font-size: 24px; }
  main { display: grid; grid-template-columns: 1fr 1fr; gap: 16px 32px; }
  section { display: grid; gap: 16px; justify-items: center; }
  h2 { margin: 0; font-size: 18px; }
  button { width: 84px; height: 84px; border: 0; border-radius: 50%; background: #333942; color: inherit;
           font: inherit; font-size: 20px; cursor: pointer; }
  button[aria-pressed="true"] { background: #fff; color: #14171c; box-shadow: 0 0 24px #ffffff80; }
  main.nedostupny { opacity: .4; pointer-events: none; }
  p { margin: 0; min-height: 1.5em; }
</style>
</head>
<body>
<h1>Oblékáček</h1>
<main id="sady"></main>
<p id="stav" role="status">Načítám…</p>
<script>
  const sady = document.getElementById('sady');
  const stav = document.getElementById('stav');
  let poradi = 0;

  function vykresli(data) {
    for (const sada of data.sady) {
      let sloupec = document.getElementById('sada-' + sada.id);
      if (!sloupec) {
        sloupec = document.createElement('section');
        sloupec.id = 'sada-' + sada.id;
        const nadpis = document.createElement('h2');
        nadpis.textContent = 'Sada ' + sada.id.toUpperCase();
        sloupec.append(nadpis);
        sada.puky.forEach((_, i) => {
          const tlacitko = document.createElement('button');
          tlacitko.textContent = sada.id.toUpperCase() + (i + 1);
          tlacitko.addEventListener('click', () => nacti(`/puk/${sada.id}/${i + 1}/toggle`, 'POST'));
          sloupec.append(tlacitko);
        });
        sady.append(sloupec);
      }
      sloupec.querySelectorAll('button').forEach((tlacitko, i) =>
        tlacitko.setAttribute('aria-pressed', sada.puky[i].splneno));
    }
    sady.classList.remove('nedostupny');
    const s = data.zbyvaS;
    stav.textContent = s ? `Zhasne za ${Math.floor(s / 60)}:${String(s % 60).padStart(2, '0')}` : 'Zhasnuto';
  }

  async function nacti(adresa, metoda) {
    const moje = ++poradi;
    try {
      const odpoved = await fetch(adresa, { method: metoda, cache: 'no-store', signal: AbortSignal.timeout(5000) });
      if (!odpoved.ok) throw new Error(odpoved.status);
      const data = await odpoved.json();
      if (moje !== poradi) return; // mezitím odešel novější dotaz
      vykresli(data);
    } catch {
      if (moje !== poradi) return;
      sady.classList.add('nedostupny');
      stav.textContent = 'Panel neodpovídá, zkouším to znovu…';
    }
  }

  async function obnovuj() {
    await nacti('/status', 'GET');
    setTimeout(obnovuj, 2000);
  }

  obnovuj();
</script>
</body>
</html>
)html";
