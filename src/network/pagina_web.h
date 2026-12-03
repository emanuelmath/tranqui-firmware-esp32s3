#pragma once

#include <pgmspace.h>

/**
 * @file pagina_web.h
 * @brief Dashboard HTML/CSS/JS almacenado en memoria flash (PROGMEM).
 */

static const char PAGINA[] PROGMEM = R"HTML(<!DOCTYPE html>
<html lang="es">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>Monitoreo Biosensorial</title>
<style>
  :root {
    --bg: #0b0f14;  --card: #141b24;  --tx: #e8eef5;  --mut: #8a99ab;
    --ok: #2ecc71;  --wa: #f1c40f;    --cr: #e74c3c;  --ac: #4cc9f0;
  }
  * { box-sizing: border-box; }
  body {
    margin: 0; min-height: 100vh; display: flex; flex-direction: column;
    font-family: system-ui, 'Segoe UI', Roboto, sans-serif;
    background: var(--bg); color: var(--tx); --st: #666;
  }
  body[data-st="0"] { --st: var(--ok); }
  body[data-st="1"] { --st: var(--wa); }
  body[data-st="2"] { --st: var(--cr); }
  header {
    padding: 18px 12px; text-align: center;
    background: linear-gradient(180deg, #111a24, #0b0f14);
    border-bottom: 1px solid #1f2a37;
  }
  h1 { margin: 0; font-size: 1.5rem; letter-spacing: .5px; }
  .banner {
    padding: 12px; text-align: center; font-weight: 700; text-transform: uppercase;
    background: var(--st); color: #000; transition: background .3s;
  }
  body[data-st="2"] .banner { color: #fff; }
  .grid {
    display: grid; grid-template-columns: repeat(auto-fit, minmax(170px, 1fr));
    gap: 14px; width: 94%; max-width: 1000px; margin: 22px auto 12px;
  }
  .card {
    background: var(--card); border-radius: 14px; padding: 16px; text-align: center;
    border-top: 3px solid var(--st); box-shadow: 0 6px 14px rgba(0, 0, 0, .25);
  }
  .card h2 {
    margin: 0; font-size: .72rem; color: var(--mut);
    letter-spacing: 1px; text-transform: uppercase;
  }
  .v { font-size: 2.4rem; font-weight: 700; margin: 8px 0 2px; font-variant-numeric: tabular-nums; }
  .v.s { font-size: 1.5rem; padding: 9px 0; }
  .v.hot { color: var(--cr); }
  .u { font-size: .82rem; color: var(--mut); }
  .wide { grid-column: 1 / -1; }
  canvas { width: 100%; height: 140px; display: block; margin-top: 8px; }
  .bar { height: 8px; background: #222d3a; border-radius: 4px; overflow: hidden; margin-top: 8px; }
  .bar i { display: block; height: 100%; width: 0; background: var(--ac); transition: width .12s; }
  footer {
    margin-top: auto; padding: 18px 0; text-align: center;
    background: #0a0d11; border-top: 1px solid #1f2a37;
  }
  footer p { margin: 4px 0; color: var(--mut); font-size: .9rem; }
  .eq { font-weight: 700; color: var(--ok); font-size: 1.05rem; }
</style>
</head>
<body data-st="1">
<header><h1>Centro de Monitoreo Biosensorial</h1></header>
<div class="banner" id="bn">Conectando…</div>
<div class="grid">
  <div class="card wide"><h2>Pletismograma (PPG)</h2><canvas id="wf" width="1000" height="160"></canvas></div>
  <div class="card"><h2>Frecuencia cardíaca</h2><div class="v" id="bpm">--</div><div class="u">BPM</div></div>
  <div class="card"><h2>Saturación SpO₂</h2><div class="v" id="spo2">--</div><div class="u">%</div></div>
  <div class="card"><h2>Variabilidad RMSSD</h2><div class="v" id="hrv">--</div><div class="u">ms · SDNN <span id="sdnn">--</span> ms</div></div>
  <div class="card"><h2>Índice de perfusión</h2><div class="v" id="pi">--</div><div class="u">%</div></div>
  <div class="card"><h2>Calidad de señal</h2><div class="v" id="q">--</div><div class="u">de 100</div></div>
  <div class="card"><h2>Fuerza</h2><div class="v" id="f">0.00</div><div class="u">N</div><div class="bar"><i id="fb"></i></div></div>
  <div class="card"><h2>Actuadores</h2><div class="v s" id="act">--</div><div class="u">motor + buzzer</div></div>
</div>
<footer>
  <p>Proyecto desarrollado e implementado por:</p>
  <p class="eq">Rodrigo Maldonado | Rodrigo Guandique | Elias Dominguez</p>
</footer>
<script>
  const $ = i => document.getElementById(i);
  const COL = ['#2ecc71', '#f1c40f', '#e74c3c'];
  const RZ = [
    'Sistema seguro y operativo', 'Sensor de pulso sin respuesta',
    'Coloque el dedo sobre el sensor', 'Estabilizando señal…',
    'Fuerza excedida', 'Pulso o SpO₂ fuera de rango'
  ];

  const cv  = $('wf');
  const cx  = cv.getContext('2d');
  const N   = 500;
  const buf = new Float32Array(N);
  let h = 0;
  let q = [];
  let acc = 0;
  let tp = performance.now();
  let last = 0;
  let es;
  let col = COL[1];

  const num = (x, d) => (x < 0 ? '--' : x.toFixed(d));

  function pintar(d) {
    document.body.dataset.st = d.st;
    col = COL[d.st];
    $('bn').textContent = RZ[d.rz] || '';
    $('bpm').textContent  = num(d.bpm, 0);
    $('spo2').textContent = num(d.spo2, 0);
    $('hrv').textContent  = num(d.hrv, 0);
    $('sdnn').textContent = num(d.sdnn, 0);
    $('pi').textContent   = d.fin ? d.pi.toFixed(2) : '--';
    $('q').textContent    = d.fin ? d.q : '--';
    $('f').textContent    = d.f.toFixed(2);
    $('fb').style.width   = Math.min(100, 100 * d.f / d.lim) + '%';
    const a = $('act');
    a.textContent = d.act ? 'ACTIVOS' : 'Apagados';
    a.classList.toggle('hot', !!d.act);
    for (const v of d.w) q.push(v);
  }

  function conectar() {
    es = new EventSource('/events');
    es.onmessage = e => { last = performance.now(); pintar(JSON.parse(e.data)); };
    es.onerror   = () => { es.close(); setTimeout(conectar, 500); };
  }

  function dibujar(t) {
    acc += (t - tp) / 10;
    tp = t;
    let k = Math.floor(acc);
    acc -= k;
    if (q.length > 30) k += q.length - 25;
    while (k-- > 0 && q.length) { buf[h] = q.shift(); h = (h + 1) % N; }

    const W = cv.width, H = cv.height;
    cx.clearRect(0, 0, W, H);
    cx.beginPath();
    for (let i = 0; i < N; i++) {
      const y = H / 2 - buf[(h + i) % N] * H / 2000 * 0.9;
      const x = i * W / (N - 1);
      if (i) cx.lineTo(x, y); else cx.moveTo(x, y);
    }
    cx.strokeStyle = col;
    cx.lineWidth = 2;
    cx.stroke();
    requestAnimationFrame(dibujar);
  }

  setInterval(() => {
    if (performance.now() - last > 1500) {
      document.body.dataset.st = 1;
      col = COL[1];
      $('bn').textContent = 'Sin enlace con el dispositivo';
    }
  }, 500);

  conectar();
  requestAnimationFrame(dibujar);
</script>
</body>
</html>)HTML";
