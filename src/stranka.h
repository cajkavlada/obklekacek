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
  button { width: 180px; height: 180px; border: 0; border-radius: 50%; background: #333942; color: inherit;
           font: inherit; font-size: 20px; cursor: pointer; }
  button[aria-pressed="true"] { background: #fff; color: #14171c; box-shadow: 0 0 48px #ffffff80; }
  button:disabled { opacity: .4; }
  p { margin: 0; min-height: 1.5em; }
</style>
</head>
<body>
<h1>Oblékáček</h1>
<button id="puk" aria-pressed="false" disabled>Puk A1</button>
<p id="stav" role="status">Načítám…</p>
<script>
  const puk = document.getElementById('puk');
  const stav = document.getElementById('stav');
  let poradi = 0;

  async function nacti(adresa, metoda) {
    const moje = ++poradi;
    try {
      const odpoved = await fetch(adresa, { method: metoda, cache: 'no-store', signal: AbortSignal.timeout(5000) });
      if (!odpoved.ok) throw new Error(odpoved.status);
      const data = await odpoved.json();
      if (moje !== poradi) return; // mezitím odešel novější dotaz
      const splneno = data.sady[0].puky[0].splneno;
      puk.setAttribute('aria-pressed', splneno);
      puk.disabled = false;
      stav.textContent = splneno ? 'Splněno' : 'Nesplněno';
    } catch {
      if (moje !== poradi) return;
      puk.disabled = true;
      stav.textContent = 'Panel neodpovídá, zkouším to znovu…';
    }
  }

  async function obnovuj() {
    await nacti('/status', 'GET');
    setTimeout(obnovuj, 2000);
  }

  puk.addEventListener('click', () => nacti('/puk/a/1/toggle', 'POST'));
  obnovuj();
</script>
</body>
</html>
)html";
