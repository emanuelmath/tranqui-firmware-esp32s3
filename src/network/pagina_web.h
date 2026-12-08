#pragma once

#include <pgmspace.h>

/**
 * @file pagina_web.h
 * @brief Dashboard responsive de Tranqui almacenado en Flash (PROGMEM).
 *        La plantilla %TOKEN% se sustituye en el servidor al entregar la página.
 */

static const char PAGINA[] PROGMEM = R"HTML(<!DOCTYPE html>
<html lang="es">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width,initial-scale=1,viewport-fit=cover">
<meta name="theme-color" content="#073047">
<title>Tranqui · Monitoreo biosensorial</title>
<style>
:root {
  color-scheme: dark;
  --brand:#09AFCA;
  --bg:#073047;
  --panel:#0b3b50;
  --panel-2:#0e4559;
  --active:#28D0C8;
  --accent:#50E0B8;
  --white:#FFFFFF;
  --muted:#a9c5d0;
  --line:rgba(153,214,224,.14);
  --ok:#50E0B8;
  --warn:#f2c879;
  --danger:#ff8a86;
  --shadow:0 18px 44px rgba(0,12,22,.2);
}
* { box-sizing:border-box; }
body {
  margin:0; min-height:100vh; background:var(--bg); color:var(--white);
  font-family:Inter,ui-sans-serif,system-ui,-apple-system,"Segoe UI",sans-serif;
  letter-spacing:.005em; -webkit-font-smoothing:antialiased;
}
button { font:inherit; }
.shell { width:min(1160px,calc(100% - 36px)); margin:0 auto; }
.topbar {
  border-bottom:1px solid var(--line);
  background:rgba(7,48,71,.92);
}
.topbar-inner {
  min-height:76px; display:flex; align-items:center; justify-content:space-between;
  gap:18px;
}
.brand { display:flex; align-items:center; gap:12px; min-width:0; }
.brand-mark {
  width:42px; height:42px; flex:0 0 42px; border-radius:50%;
  display:grid; place-items:center; color:var(--bg);
  background:linear-gradient(145deg,var(--active),var(--accent));
  box-shadow:0 0 0 5px rgba(40,208,200,.09);
}
.brand-mark svg { width:25px; height:25px; }
.brand-name { margin:0; font-size:1.35rem; font-weight:760; letter-spacing:-.04em; }
.brand-sub { margin:2px 0 0; color:var(--muted); font-size:.76rem; }
.connection {
  display:flex; align-items:center; gap:9px; color:var(--muted);
  font-size:.84rem; white-space:nowrap;
}
.dot { width:8px; height:8px; border-radius:50%; background:var(--warn); }
.connection[data-online="true"] .dot { background:var(--accent); box-shadow:0 0 0 4px rgba(80,224,184,.12); }
main { padding:30px 0 40px; }
.intro { display:flex; align-items:flex-end; justify-content:space-between; gap:24px; margin-bottom:22px; }
.eyebrow { color:var(--active); text-transform:uppercase; letter-spacing:.14em; font-size:.7rem; font-weight:750; }
h1 { font-size:clamp(1.5rem,3vw,2.15rem); line-height:1.15; letter-spacing:-.04em; margin:8px 0 6px; }
.intro p { margin:0; color:var(--muted); font-size:.94rem; line-height:1.6; max-width:650px; }
.live-pill {
  display:inline-flex; align-items:center; gap:8px; border:1px solid var(--line);
  border-radius:999px; padding:9px 13px; color:var(--muted); font-size:.78rem;
}
.live-pill b { color:var(--accent); font-weight:700; }
.layout { display:grid; grid-template-columns:minmax(0,1.2fr) minmax(320px,.8fr); gap:18px; align-items:stretch; }
.panel {
  background:linear-gradient(155deg,rgba(15,69,89,.96),rgba(9,54,75,.98));
  border:1px solid var(--line); border-radius:20px; box-shadow:var(--shadow);
}
.breath-panel { padding:24px; display:flex; flex-direction:column; min-height:390px; }
.panel-heading { display:flex; justify-content:space-between; align-items:flex-start; gap:12px; }
.panel-heading h2 { margin:0; font-size:1.12rem; letter-spacing:-.02em; }
.panel-heading p { color:var(--muted); margin:6px 0 0; font-size:.83rem; line-height:1.5; }
.mode-tag {
  border:1px solid rgba(40,208,200,.28); color:var(--active);
  background:rgba(40,208,200,.08); border-radius:999px;
  padding:7px 10px; font-size:.72rem; font-weight:750; white-space:nowrap;
}
.breath-content { display:grid; grid-template-columns:minmax(190px,.9fr) minmax(200px,1.1fr); gap:22px; align-items:center; flex:1; padding:22px 0 8px; }
.orb-wrap { display:grid; place-items:center; min-height:210px; }
.orb {
  width:clamp(150px,19vw,205px); aspect-ratio:1; border-radius:50%;
  display:grid; place-items:center; position:relative;
  background:radial-gradient(circle at 38% 30%,rgba(255,255,255,.38),transparent 24%),
             radial-gradient(circle at 50% 50%,rgba(40,208,200,.52),rgba(9,175,202,.26) 58%,rgba(9,175,202,.08) 72%);
  border:1px solid rgba(80,224,184,.72);
  box-shadow:0 0 0 12px rgba(40,208,200,.06),0 0 55px rgba(9,175,202,.22),inset 0 0 35px rgba(255,255,255,.08);
  transform:scale(.88); transition-property:transform; transition-timing-function:ease-in-out;
}
.orb::before,.orb::after {
  content:""; position:absolute; inset:-13px; border:1px solid rgba(80,224,184,.25);
  border-radius:50%;
}
.orb::after { inset:-25px; border-color:rgba(40,208,200,.12); }
.orb-center { text-align:center; z-index:1; padding:12px; }
.orb-count { font-size:3rem; line-height:1; font-weight:720; letter-spacing:-.07em; font-variant-numeric:tabular-nums; }
.orb-caption { margin-top:7px; color:#e0fffa; font-size:.75rem; letter-spacing:.11em; text-transform:uppercase; font-weight:750; }
.phase-copy { min-width:0; }
.phase-label { color:var(--accent); font-size:.72rem; letter-spacing:.13em; text-transform:uppercase; font-weight:780; }
.phase-copy h3 { font-size:clamp(1.25rem,2.4vw,1.75rem); letter-spacing:-.04em; margin:8px 0; }
.phase-copy p { margin:0; color:var(--muted); font-size:.9rem; line-height:1.65; }
.step-row { display:grid; grid-template-columns:repeat(3,1fr); gap:8px; margin-top:16px; }
.step {
  border:1px solid var(--line); border-radius:12px; padding:10px 9px;
  color:var(--muted); background:rgba(4,36,52,.18);
}
.step strong { display:block; font-size:1rem; color:var(--white); }
.step span { display:block; margin-top:3px; font-size:.69rem; }
.step.active { border-color:rgba(80,224,184,.55); background:rgba(40,208,200,.1); }
.step.active strong { color:var(--accent); }
.actions { display:flex; align-items:center; gap:10px; flex-wrap:wrap; margin-top:10px; }
.btn {
  min-height:44px; border-radius:12px; padding:0 17px; border:1px solid transparent;
  cursor:pointer; font-weight:740; font-size:.86rem; transition:transform .16s,background .16s,border-color .16s;
}
.btn:focus-visible { outline:3px solid rgba(80,224,184,.45); outline-offset:3px; }
.btn:active { transform:translateY(1px); }
.btn-primary { background:var(--active); color:#043b4d; }
.btn-primary:hover { background:#53e4dc; }
.btn-secondary { background:transparent; color:var(--white); border-color:rgba(169,197,208,.28); }
.btn-secondary:hover { border-color:var(--active); }
.btn:disabled { opacity:.48; cursor:not-allowed; }
.help-note { margin:11px 0 0; color:var(--muted); font-size:.73rem; line-height:1.55; }
.metrics { display:grid; grid-template-columns:repeat(2,minmax(0,1fr)); gap:12px; }
.metric { padding:17px 17px 15px; min-height:112px; }
.metric-top { display:flex; align-items:center; justify-content:space-between; gap:8px; }
.metric-label { color:var(--muted); font-size:.75rem; line-height:1.35; }
.metric-icon {
  width:29px; height:29px; border-radius:9px; display:grid; place-items:center;
  background:rgba(40,208,200,.1); color:var(--active); font-size:.92rem;
}
.metric-value { margin:12px 0 2px; font-size:2rem; line-height:1; font-weight:720; letter-spacing:-.055em; font-variant-numeric:tabular-nums; }
.metric-unit { color:var(--muted); font-size:.72rem; }
.metric-sub { color:var(--muted); font-size:.69rem; margin-top:7px; }
.metric.full { grid-column:1 / -1; min-height:94px; }
.strength-row { display:flex; justify-content:space-between; gap:12px; align-items:baseline; }
.meter { height:6px; background:rgba(1,28,43,.42); border-radius:99px; overflow:hidden; margin-top:9px; }
.meter span { display:block; height:100%; width:0; background:linear-gradient(90deg,var(--brand),var(--accent)); border-radius:99px; transition:width .2s; }
.lower { display:grid; grid-template-columns:minmax(0,1.35fr) minmax(250px,.65fr); gap:18px; margin-top:18px; }
.wave-panel,.status-panel { padding:19px 21px; }
.wave-title { display:flex; align-items:center; justify-content:space-between; gap:12px; }
.wave-title h2,.status-panel h2 { margin:0; font-size:.96rem; }
.wave-title span { color:var(--muted); font-size:.7rem; }
canvas { display:block; width:100%; height:132px; margin-top:12px; }
.status-panel p { color:var(--muted); font-size:.82rem; line-height:1.55; margin:10px 0 0; }
.status-state { display:inline-flex; align-items:center; gap:8px; color:var(--accent); font-size:.78rem; font-weight:720; margin-top:14px; }
.status-state[data-level="1"] { color:var(--warn); }
.status-state[data-level="2"] { color:var(--danger); }
.disclaimer {
  margin-top:18px; border-left:3px solid var(--brand); padding:10px 13px;
  color:var(--muted); font-size:.74rem; line-height:1.6; background:rgba(4,36,52,.2);
  border-radius:0 9px 9px 0;
}
footer { border-top:1px solid var(--line); padding:18px 0 24px; color:var(--muted); font-size:.72rem; text-align:center; }
@media (max-width:850px) {
  .layout { grid-template-columns:1fr; }
  .breath-panel { min-height:0; }
  .metrics { grid-template-columns:repeat(3,minmax(0,1fr)); }
  .lower { grid-template-columns:1fr; }
}
@media (max-width:570px) {
  .shell { width:min(100% - 24px,1160px); }
  .topbar-inner { min-height:66px; }
  .brand-mark { width:37px; height:37px; flex-basis:37px; }
  .brand-name { font-size:1.18rem; }
  .brand-sub { font-size:.67rem; }
  .connection { font-size:.72rem; gap:6px; }
  main { padding:23px 0 30px; }
  .intro { display:block; }
  .live-pill { margin-top:14px; }
  .breath-panel { padding:19px 16px; }
  .breath-content { grid-template-columns:1fr; gap:12px; padding:16px 0 8px; }
  .orb-wrap { min-height:190px; }
  .orb { width:158px; }
  .phase-copy { text-align:center; }
  .step-row { max-width:360px; margin:15px auto 0; }
  .actions { display:grid; grid-template-columns:1fr 1fr; }
  .btn { padding:0 10px; }
  .metrics { grid-template-columns:repeat(2,minmax(0,1fr)); gap:9px; }
  .metric { padding:14px; min-height:104px; }
  .metric-value { font-size:1.8rem; }
}
@media (prefers-reduced-motion:reduce) {
  *,*::before,*::after { scroll-behavior:auto !important; transition-duration:.01ms !important; animation-duration:.01ms !important; }
}
</style>
</head>
<body>
<div class="topbar">
  <div class="shell topbar-inner">
    <div class="brand">
      <div class="brand-mark" aria-hidden="true">
        <svg viewBox="0 0 32 32" fill="none"><path d="M4 17h5l3-8 5 15 4-11 3 4h4" stroke="currentColor" stroke-width="2.4" stroke-linecap="round" stroke-linejoin="round"/><circle cx="16" cy="16" r="14" stroke="currentColor" stroke-opacity=".35" stroke-width="1.2"/></svg>
      </div>
      <div><p class="brand-name">tranqui</p><p class="brand-sub">Monitoreo biosensorial</p></div>
    </div>
    <div class="connection" id="connection" data-online="false"><span class="dot"></span><span id="connectionText">Conectando dispositivo</span></div>
  </div>
</div>
<main class="shell">
  <section class="intro">
    <div>
      <div class="eyebrow">Panel de acompañamiento</div>
      <h1>Tu estado, en tiempo real.</h1>
      <p>Consulta las señales del dispositivo y utiliza la guía respiratoria a tu propio ritmo, con acompañamiento del profesional cuando corresponda.</p>
    </div>
    <div class="live-pill"><span>●</span><b>Lectura en vivo</b><span>· actualización continua</span></div>
  </section>

  <section class="layout" aria-label="Panel principal">
    <article class="panel breath-panel">
      <div class="panel-heading">
        <div><h2>Respiración guiada</h2><p>Una pausa acompañada por el buzzer del dispositivo.</p></div>
        <span class="mode-tag">CICLO 4 · 4 · 8</span>
      </div>
      <div class="breath-content">
        <div class="orb-wrap">
          <div class="orb" id="orb" aria-hidden="true">
            <div class="orb-center"><div class="orb-count" id="count">4</div><div class="orb-caption" id="orbCaption">Listo</div></div>
          </div>
        </div>
        <div class="phase-copy">
          <div class="phase-label" id="phaseLabel">Cuando estés preparado</div>
          <h3 id="phaseTitle">Comienza con calma.</h3>
          <p id="phaseText">Pulsa “Iniciar ejercicio”. Sigue las indicaciones para inhalar durante 4 segundos, sostener suavemente durante 4 y exhalar durante 8.</p>
          <div class="step-row" aria-label="Fases del ejercicio">
            <div class="step" id="step0"><strong>04 s</strong><span>Inhala</span></div>
            <div class="step" id="step1"><strong>04 s</strong><span>Sostén</span></div>
            <div class="step" id="step2"><strong>08 s</strong><span>Exhala</span></div>
          </div>
        </div>
      </div>
      <div class="actions">
        <button class="btn btn-primary" id="startBtn" type="button" disabled>Iniciar ejercicio</button>
        <button class="btn btn-secondary" id="stopBtn" type="button" disabled>Detener</button>
      </div>
      <p class="help-note" id="breathHelp">El buzzer emite un aviso breve al inicio de cada fase. No fuerces la respiración; puedes detener el ejercicio en cualquier momento.</p>
    </article>

    <section class="metrics" aria-label="Indicadores biométricos">
      <article class="panel metric">
        <div class="metric-top"><span class="metric-label">Frecuencia cardíaca</span><span class="metric-icon">♡</span></div>
        <div class="metric-value" id="bpm">—</div><div class="metric-unit">latidos por minuto</div>
      </article>
      <article class="panel metric">
        <div class="metric-top"><span class="metric-label">Oxigenación</span><span class="metric-icon">O₂</span></div>
        <div class="metric-value" id="spo2">—</div><div class="metric-unit">SpO₂ · %</div>
      </article>
      <article class="panel metric">
        <div class="metric-top"><span class="metric-label">Variabilidad cardíaca</span><span class="metric-icon">≈</span></div>
        <div class="metric-value" id="hrv">—</div><div class="metric-unit">RMSSD · ms</div><div class="metric-sub">SDNN: <span id="sdnn">—</span> ms</div>
      </article>
      <article class="panel metric">
        <div class="metric-top"><span class="metric-label">Índice de perfusión</span><span class="metric-icon">◌</span></div>
        <div class="metric-value" id="pi">—</div><div class="metric-unit">PI · %</div>
      </article>
      <article class="panel metric">
        <div class="metric-top"><span class="metric-label">Calidad de señal</span><span class="metric-icon">⌁</span></div>
        <div class="metric-value" id="quality">—</div><div class="metric-unit">escala de 0 a 100</div>
      </article>
      <article class="panel metric">
        <div class="metric-top"><span class="metric-label">Actuadores</span><span class="metric-icon">⌁</span></div>
        <div class="metric-value" id="actuators" style="font-size:1.12rem;margin-top:18px">En reposo</div><div class="metric-unit">motor de vibración / buzzer</div>
      </article>
      <article class="panel metric full">
        <div class="metric-top"><span class="metric-label">Fuerza de agarre</span><span class="metric-unit">Newton (N)</span></div>
        <div class="strength-row"><div class="metric-value" id="force" style="font-size:1.65rem">0.00</div><div class="metric-sub">Límite configurado: <span id="limit">2.0</span> N</div></div>
        <div class="meter"><span id="forceBar"></span></div>
      </article>
    </section>
  </section>

  <section class="lower">
    <article class="panel wave-panel">
      <div class="wave-title"><h2>Señal de pulso (PPG)</h2><span>Lectura del sensor óptico</span></div>
      <canvas id="wave" aria-label="Gráfico de señal PPG"></canvas>
    </article>
    <article class="panel status-panel">
      <h2>Estado del dispositivo</h2>
      <div class="status-state" id="statusState" data-level="1"><span class="dot"></span><span id="statusText">Esperando datos</span></div>
      <p id="statusDetail">Conecta el navegador a la red del dispositivo para comenzar a recibir mediciones.</p>
    </article>
  </section>

  <div class="disclaimer">
    <strong>Uso orientativo:</strong> este prototipo no es un dispositivo médico ni proporciona diagnósticos. Las mediciones pueden verse afectadas por el movimiento, el ajuste del sensor y las condiciones de uso. La respiración guiada es voluntaria: detente y vuelve a respirar con normalidad si sientes mareo, falta de aire o incomodidad.
  </div>
</main>
<footer><div class="shell">Tranqui · Herramienta de acompañamiento biosensorial</div></footer>

<script>
'use strict';
const TOKEN = '%TOKEN%';
const $ = id => document.getElementById(id);
const PHASES = [
  {name:'Inhala',title:'Toma aire suavemente.',copy:'Inspira por la nariz durante 4 segundos, sin llenar los pulmones a la fuerza.',duration:4},
  {name:'Sostén',title:'Mantén el aire con suavidad.',copy:'Permanece 4 segundos sin tensarte. Si no te resulta cómodo, continúa respirando con normalidad.',duration:4},
  {name:'Exhala',title:'Suelta el aire lentamente.',copy:'Exhala de forma tranquila durante 8 segundos. No fuerces el vaciado de los pulmones.',duration:8}
];
const REASONS = [
  'Dispositivo en funcionamiento',
  'El sensor de pulso no responde',
  'Coloca el dedo sobre el sensor óptico',
  'Estabilizando la señal del sensor',
  'Alerta de fuerza: reduce el agarre',
  'Lectura fisiológica fuera de los umbrales configurados'
];
const STATE_NAMES = ['En rango','Precaución','Atención'];
const cv = $('wave');
const ctx = cv.getContext('2d');
const samples = new Float32Array(360);
let head = 0, pending = [], lastPacket = 0, lastPhase = -1, latest = null;
let online = false, eventSource = null;
const number = (v,d=0) => (typeof v === 'number' && Number.isFinite(v) && v >= 0) ? v.toFixed(d) : '—';

function setConnection(value) {
  online = value;
  $('connection').dataset.online = value ? 'true' : 'false';
  $('connectionText').textContent = value ? 'Dispositivo conectado' : 'Sin conexión';
  $('startBtn').disabled = !value || !!(latest && latest.breath);
  $('stopBtn').disabled = !value || !(latest && latest.breath);
}
function setPhase(phase, seconds, active) {
  const orb = $('orb');
  if (!active) {
    lastPhase = -1;
    orb.style.transitionDuration = '.5s';
    orb.style.transform = 'scale(.88)';
    $('count').textContent = '4';
    $('orbCaption').textContent = 'Listo';
    $('phaseLabel').textContent = 'Cuando estés preparado';
    $('phaseTitle').textContent = 'Comienza con calma.';
    $('phaseText').textContent = 'Pulsa “Iniciar ejercicio”. Sigue las indicaciones para inhalar durante 4 segundos, sostener suavemente durante 4 y exhalar durante 8.';
    for(let i=0;i<3;i++) $('step'+i).classList.remove('active');
    return;
  }
  const item = PHASES[phase] || PHASES[0];
  $('count').textContent = String(seconds);
  $('orbCaption').textContent = item.name;
  $('phaseLabel').textContent = 'Ahora · '+item.name;
  $('phaseTitle').textContent = item.title;
  $('phaseText').textContent = item.copy;
  for(let i=0;i<3;i++) $('step'+i).classList.toggle('active',i===phase);
  if (lastPhase !== phase) {
    orb.style.transitionDuration = item.duration+'s';
    if (phase === 0) {
      orb.style.transform = 'scale(.88)';
      requestAnimationFrame(() => { orb.style.transform = 'scale(1.16)'; });
    } else if (phase === 1) {
      orb.style.transform = 'scale(1.16)';
    } else {
      orb.style.transform = 'scale(.88)';
    }
    lastPhase = phase;
  }
}
function updateStatus(d) {
  const state = Math.min(2,Math.max(0,Number(d.st)||0));
  $('statusState').dataset.level = state;
  $('statusText').textContent = STATE_NAMES[state];
  $('statusDetail').textContent = REASONS[d.rz] || 'Estado actualizado.';
}
function paint(d) {
  latest = d; lastPacket = performance.now();
  $('bpm').textContent = number(d.bpm);
  $('spo2').textContent = number(d.spo2);
  $('hrv').textContent = number(d.hrv);
  $('sdnn').textContent = number(d.sdnn);
  $('pi').textContent = number(d.pi,2);
  $('quality').textContent = (d.fin && Number.isFinite(d.q)) ? String(d.q) : '—';
  $('force').textContent = number(d.f,2);
  $('limit').textContent = number(d.lim,1);
  $('forceBar').style.width = (Number.isFinite(d.f) && Number.isFinite(d.lim) && d.lim>0) ? Math.min(100,100*d.f/d.lim)+'%' : '0%';
  $('actuators').textContent = d.act ? 'Alerta activa' : 'En reposo';
  $('actuators').style.color = d.act ? 'var(--danger)' : 'var(--white)';
  setPhase(Number(d.phase)||0,Number(d.left)||0,!!d.breath);
  $('startBtn').disabled = !online || !!d.breath;
  $('stopBtn').disabled = !online || !d.breath;
  updateStatus(d);
  if (Array.isArray(d.w)) {
    for (const n of d.w) {
      if (Number.isFinite(n)) pending.push(n);
    }
    if (pending.length > 720) pending.splice(0,pending.length-720);
  }
}
async function command(action) {
  const button = action === 'start' ? $('startBtn') : $('stopBtn');
  button.disabled = true;
  try {
    const response = await fetch('/api/breath/'+action+'?token='+encodeURIComponent(TOKEN), {
      method:'POST', headers:{'Accept':'application/json'}, cache:'no-store'
    });
    if (!response.ok) throw new Error('No se pudo enviar la orden ('+response.status+').');
    // Refleja la orden aceptada inmediatamente; la telemetría SSE confirma el estado.
    if (!latest) latest = {};
    latest.breath = action === 'start' ? 1 : 0;
    setPhase(0,4,action === 'start');
    if (action === 'start') $('breathHelp').textContent = 'Ejercicio iniciado. Sigue las fases indicadas y el aviso sonoro del dispositivo.';
    else $('breathHelp').textContent = 'Ejercicio detenido. Puedes volver a respirar con normalidad.';
  } catch (error) {
    $('breathHelp').textContent = error.message || 'No se pudo contactar con el dispositivo.';
  } finally {
    if (online) {
      $('startBtn').disabled = !!(latest && latest.breath);
      $('stopBtn').disabled = !(latest && latest.breath);
    }
  }
}
function connect() {
  if (eventSource) eventSource.close();
  eventSource = new EventSource('/events');
  eventSource.onopen = () => setConnection(true);
  eventSource.onmessage = event => {
    try { paint(JSON.parse(event.data)); setConnection(true); }
    catch (err) { console.warn('Paquete de telemetría no válido',err); }
  };
  eventSource.onerror = () => setConnection(false);
}
function resizeCanvas() {
  const rect = cv.getBoundingClientRect();
  const dpr = Math.min(window.devicePixelRatio||1,2);
  cv.width = Math.max(1,Math.round(rect.width*dpr));
  cv.height = Math.max(1,Math.round(rect.height*dpr));
  ctx.setTransform(dpr,0,0,dpr,0,0);
}
function draw() {
  const rect = cv.getBoundingClientRect(), w = rect.width, h = rect.height;
  if (pending.length) {
    const count = Math.min(pending.length,120);
    for(let i=0;i<count;i++) { samples[head]=pending.shift(); head=(head+1)%samples.length; }
  }
  ctx.clearRect(0,0,w,h);
  ctx.strokeStyle='rgba(169,197,208,.10)'; ctx.lineWidth=1;
  for(let i=1;i<4;i++) { const y=h*i/4; ctx.beginPath(); ctx.moveTo(0,y); ctx.lineTo(w,y); ctx.stroke(); }
  ctx.beginPath();
  for(let i=0;i<samples.length;i++) {
    const x=i*w/(samples.length-1), y=h/2-(samples[(head+i)%samples.length]/1000)*(h*.39);
    if(i===0) ctx.moveTo(x,y); else ctx.lineTo(x,y);
  }
  ctx.strokeStyle='#50E0B8'; ctx.lineWidth=1.7; ctx.lineJoin='round'; ctx.stroke();
  requestAnimationFrame(draw);
}
$('startBtn').addEventListener('click',()=>command('start'));
$('stopBtn').addEventListener('click',()=>command('stop'));
window.addEventListener('resize',resizeCanvas,{passive:true});
setInterval(()=>{ if(lastPacket && performance.now()-lastPacket>1800) setConnection(false); },500);
resizeCanvas(); connect(); requestAnimationFrame(draw);
</script>
</body>
</html>)HTML";
