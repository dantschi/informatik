// Wandelt eine SVG-Datei mit Chromium (Playwright) in eine PNG-Datei mit
// doppelter Auflösung um; die PNG liegt neben der SVG.
// Aufruf aus dem Repository-Stamm: node code/abbildungen/svg_zu_png.js <datei.svg>
const { chromium } = require('playwright');
const fs = require('fs');
const path = require('path');

(async () => {
  const quelle = path.resolve(process.argv[2]);
  const svg = fs.readFileSync(quelle, 'utf8');
  const breite = Number(/width="(\d+)"/.exec(svg)[1]);
  const hoehe = Number(/height="(\d+)"/.exec(svg)[1]);
  const browser = await chromium.launch();
  const seite = await browser.newPage({ viewport: { width: breite, height: hoehe }, deviceScaleFactor: 2 });
  await seite.setContent(`<html><body style="margin:0">${svg}</body></html>`);
  const ziel = quelle.replace(/\.svg$/, '.png');
  await seite.screenshot({ path: ziel, clip: { x: 0, y: 0, width: breite, height: hoehe } });
  await browser.close();
  console.log(ziel);
})();
