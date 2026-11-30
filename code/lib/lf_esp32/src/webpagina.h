// webpagina.h - GEGENEREERD uit code/web/index.html door code/web/maak_header.py. Niet met de hand wijzigen.
#pragma once
#include <pgmspace.h>

static const char WEBPAGINA[] PROGMEM = R"rawpagina(<!doctype html>
<html lang="nl">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1, viewport-fit=cover">
<meta name="theme-color" content="#1f2a33">
<title>Linefollower</title>
<style>
:root {
--werkblad: #1f2a33;
--paneel: #283742;
--rand: #3a4b57;
--papier: #ffffff;
--inkt: #000000;
--tekst: #e8eef2;
--zacht: #93a6b3;
--geel: #ffc400;
--rood: #e53935;
--groen: #43a047;
--blauw: #64b5f6;
--r: 10px;
}
* { box-sizing: border-box; }
html { -webkit-text-size-adjust: 100%; }
body {
margin: 0; background: var(--werkblad); color: var(--tekst);
font: 16px/1.45 system-ui, -apple-system, "Segoe UI", Roboto, sans-serif;
padding-bottom: calc(88px + env(safe-area-inset-bottom));
}
button, input, select { font: inherit; color: inherit; }
button { cursor: pointer; }
:focus-visible { outline: 3px solid var(--blauw); outline-offset: 2px; }
.num { font-variant-numeric: tabular-nums; }
header {
position: sticky; top: 0; z-index: 5; background: var(--werkblad);
display: flex; align-items: center; gap: 10px; padding: 10px 16px 8px;
border-bottom: 1px solid var(--rand);
}
header h1 { font-size: 17px; margin: 0; font-weight: 650; letter-spacing: .01em; flex: 1; }
.chip {
display: inline-flex; align-items: center; gap: 6px; padding: 3px 10px; border-radius: 999px;
background: var(--paneel); font-size: 14px; white-space: nowrap;
}
.punt { width: 8px; height: 8px; border-radius: 50%; background: var(--zacht); }
.chip.ok .punt { background: var(--groen); }
.chip.weg .punt { background: var(--rood); }
.chip.laag { color: #fff; background: var(--rood); }
.baan { padding: 14px 16px 6px; }
.papier {
position: relative; background: var(--papier); border-radius: 6px; height: 132px; overflow: hidden;
box-shadow: inset 0 0 0 1px #d7dde1;
}
.lijn {
position: absolute; top: 0; bottom: 0; width: 18.5%; margin-left: -9.25%; left: 50%;
background: var(--inkt); transition: left .12s linear, opacity .2s;
}
.lijn.kwijt { opacity: 0; }
.sensoren {
position: absolute; left: 6%; right: 6%; bottom: 10px; height: 64px;
display: grid; grid-template-columns: repeat(8, 1fr); gap: 6%;
}
.sensor {
position: relative; background: rgba(255,255,255,.85); border: 1.5px solid #8a9aa5; border-radius: 4px;
overflow: hidden;
}
.sensor i { position: absolute; left: 0; right: 0; bottom: 0; height: 0; background: var(--geel); transition: height .12s linear; }
.sensor b {
position: absolute; left: 0; right: 0; top: 2px; text-align: center; font-size: 11px; font-weight: 600; color: #37474f;
}
.neus {
position: absolute; top: 8px; left: 50%; transform: translateX(-50%);
font-size: 13px; color: #37474f; background: rgba(255,255,255,.9); padding: 1px 8px; border-radius: 4px;
}
.baanlegende { display: flex; justify-content: space-between; color: var(--zacht); font-size: 13px; padding: 6px 2px 0; }
nav {
display: grid; grid-template-columns: repeat(4, 1fr); gap: 4px; margin: 10px 16px 0;
background: var(--paneel); border-radius: var(--r); padding: 4px;
}
nav button {
border: 0; background: none; padding: 9px 2px; border-radius: 7px; font-size: 15px; color: var(--zacht);
}
nav button[aria-selected="true"] { background: var(--werkblad); color: var(--tekst); font-weight: 600; }
main { padding: 6px 16px 16px; }
section[hidden] { display: none; }
h2 { font-size: 15px; font-weight: 650; margin: 22px 0 8px; color: var(--tekst); }
p.uitleg { color: var(--zacht); font-size: 14px; margin: 4px 0 10px; }
.metingen { display: grid; grid-template-columns: repeat(3, 1fr); gap: 1px; background: var(--rand); border-radius: var(--r); overflow: hidden; margin-top: 14px; }
.metingen div { background: var(--paneel); padding: 10px 12px; }
.metingen span { display: block; color: var(--zacht); font-size: 13px; }
.metingen strong { font-size: 20px; font-weight: 600; }
.groep { background: var(--paneel); border-radius: var(--r); padding: 4px 14px; margin-bottom: 12px; }
.param { padding: 12px 0; border-top: 1px solid var(--rand); }
.param:first-child { border-top: 0; }
.param .rij { display: flex; align-items: center; gap: 10px; }
.param label { flex: 1; font-weight: 600; }
.param small { display: block; color: var(--zacht); font-size: 13px; font-weight: 400; }
.param input[type=number] {
width: 104px; padding: 8px 10px; border-radius: 8px; border: 1px solid var(--rand); background: var(--werkblad);
text-align: right; font-variant-numeric: tabular-nums;
}
.param input[type=range] { width: 100%; margin: 10px 0 0; accent-color: var(--geel); height: 28px; }
.param.bewaard input[type=number] { border-color: var(--groen); }
.param.fout input[type=number] { border-color: var(--rood); }
.schakel { position: relative; width: 52px; height: 30px; flex: none; }
.schakel input { position: absolute; inset: 0; opacity: 0; margin: 0; }
.schakel span { position: absolute; inset: 0; border-radius: 999px; background: var(--rand); transition: background .15s; pointer-events: none; }
.schakel span::after { content: ""; position: absolute; top: 3px; left: 3px; width: 24px; height: 24px; border-radius: 50%; background: #fff; transition: transform .15s; }
.schakel input:checked + span { background: var(--groen); }
.schakel input:checked + span::after { transform: translateX(22px); }
.knoppen { display: grid; grid-template-columns: 1fr 1fr; gap: 8px; }
.knop {
border: 1px solid var(--rand); background: var(--paneel); border-radius: var(--r); padding: 13px 12px;
font-weight: 600; text-align: center;
}
.knop:active { transform: translateY(1px); }
.knop.vol { grid-column: 1 / -1; width: 100%; }
.knop.licht { background: var(--papier); color: #111; border-color: var(--papier); }
.knop.donker { background: #000; border-color: #000; color: #fff; }
.knop[disabled] { opacity: .45; }
.knop.gevaar { color: #ffb4b0; }
ol.stappen { margin: 0; padding: 0 0 0 0; list-style: none; counter-reset: stap; }
ol.stappen li { counter-increment: stap; position: relative; padding: 0 0 14px 38px; }
ol.stappen li::before {
content: counter(stap); position: absolute; left: 0; top: 0; width: 26px; height: 26px; border-radius: 50%;
background: var(--paneel); border: 1px solid var(--rand); text-align: center; line-height: 25px; font-size: 14px; font-weight: 600;
}
table { width: 100%; border-collapse: collapse; font-size: 14px; font-variant-numeric: tabular-nums; }
th, td { padding: 6px 4px; text-align: right; border-bottom: 1px solid var(--rand); }
th:first-child, td:first-child { text-align: left; color: var(--zacht); font-weight: 400; }
th { color: var(--zacht); font-weight: 500; }
.tabelvak { background: var(--paneel); border-radius: var(--r); padding: 6px 12px; overflow-x: auto; }
.motor { background: var(--paneel); border-radius: var(--r); padding: 12px 14px; }
.motor .rij { display: flex; gap: 8px; align-items: center; }
.motor input[type=range] { flex: 1; accent-color: var(--geel); }
.keuzes { display: grid; grid-template-columns: 1fr 1fr; gap: 8px; }
.keuze { display: flex; align-items: center; gap: 10px; background: var(--paneel); border-radius: var(--r); padding: 10px 12px; }
.keuze span { flex: 1; font-size: 15px; }
.terminal { display: flex; gap: 8px; }
.terminal input { flex: 1; min-width: 0; padding: 11px 12px; border-radius: var(--r); border: 1px solid var(--rand); background: var(--werkblad); }
pre#log {
background: #11181e; border-radius: var(--r); padding: 10px 12px; font-size: 13px; line-height: 1.4;
height: 190px; overflow: auto; margin: 8px 0 0; white-space: pre-wrap; color: #cfd8dc;
}
.rijbalk {
position: fixed; left: 0; right: 0; bottom: 0; z-index: 6; display: grid; grid-template-columns: 1fr 1fr; gap: 10px;
padding: 10px 16px calc(10px + env(safe-area-inset-bottom)); background: rgba(31,42,51,.96);
border-top: 1px solid var(--rand);
}
.rijbalk button { border: 0; border-radius: 14px; padding: 16px; font-size: 19px; font-weight: 750; letter-spacing: .02em; }
#start { background: var(--geel); color: #1b1300; }
#stop { background: var(--rood); color: #fff; }
.rijbalk.rijdt #start { opacity: .4; }
#melding {
position: fixed; left: 16px; right: 16px; bottom: calc(92px + env(safe-area-inset-bottom)); z-index: 7;
background: #eceff1; color: #102027; border-radius: var(--r); padding: 10px 14px; font-size: 15px;
transform: translateY(12px); opacity: 0; transition: opacity .18s, transform .18s; pointer-events: none;
}
#melding.toon { opacity: 1; transform: none; }
#melding.fout { background: #ffcdd2; color: #4a0000; }
.offline { margin: 12px 16px 0; background: #4a2323; color: #ffd7d4; border-radius: var(--r); padding: 10px 14px; font-size: 14px; }
@media (min-width: 720px) { body { max-width: 720px; margin: 0 auto; } .rijbalk { max-width: 720px; margin: 0 auto; } }
@media (prefers-reduced-motion: reduce) { * { transition: none !important; } }
</style>
</head>
<body>
<header>
<h1>Linefollower</h1>
<span class="chip" id="verbinding"><span class="punt"></span><span id="verbindingtekst">verbinden</span></span>
<span class="chip num" id="batterij">– V</span>
</header>
<div class="offline" id="offline" hidden>Geen antwoord van de robot. Is je gsm verbonden met het wifinetwerk <b>linefollower</b>? Staat de robot aan?</div>
<div class="baan" aria-label="Wat de sensoren nu zien">
<div class="papier">
<div class="lijn" id="lijn"></div>
<div class="neus num" id="positie">positie –</div>
<div class="sensoren" id="sensoren"></div>
</div>
<div class="baanlegende"><span>links</span><span id="lijnstatus">–</span><span>rechts</span></div>
</div>
<nav role="tablist">
<button role="tab" aria-selected="true" data-tab="rijden">Rijden</button>
<button role="tab" aria-selected="false" data-tab="kalibratie">Kalibratie</button>
<button role="tab" aria-selected="false" data-tab="parameters">Parameters</button>
<button role="tab" aria-selected="false" data-tab="test">Test</button>
</nav>
<main>
<section id="tab-rijden" role="tabpanel">
<div class="metingen">
<div><span>toestand</span><strong id="toestand">–</strong></div>
<div><span>wiel links</span><strong class="num" id="vl">–</strong></div>
<div><span>wiel rechts</span><strong class="num" id="vr">–</strong></div>
<div><span>batterij</span><strong class="num" id="vbat">–</strong></div>
<div><span>cyclus</span><strong class="num" id="cyclus">–</strong></div>
<div><span>rekentijd max</span><strong class="num" id="rekentijd">–</strong></div>
</div>
<h2>Snel bijstellen</h2>
<div class="groep" id="snel"></div>
<p class="uitleg">Elke wijziging wordt meteen bewaard in de robot. Tijdens het rijden gebeurt dat zodra hij stopt.</p>
</section>
<section id="tab-kalibratie" role="tabpanel" hidden>
<h2>Kalibreren over de lijn</h2>
<ol class="stappen">
<li>Zet de robot met de sensoren over de zwarte lijn.</li>
<li><button class="knop vol" id="kalstart">Kalibratie starten</button></li>
<li>Schuif de robot een paar keer langzaam dwars over de lijn, tot elke sensor wit en zwart gezien heeft. De gele balken moeten telkens helemaal vol en leeg gaan.</li>
<li><button class="knop vol" id="kalstop" disabled>Kalibratie klaar</button></li>
</ol>
<h2>Of per kleur</h2>
<p class="uitleg">Zet alle sensoren op het witte papier en tik op wit. Zet ze daarna allemaal op zwart en tik op zwart.</p>
<div class="knoppen">
<button class="knop licht" data-cmd="calibrate white" data-ok="Wit bewaard">Wit meten</button>
<button class="knop donker" data-cmd="calibrate black" data-ok="Zwart bewaard">Zwart meten</button>
</div>
<h2>Meetwaarden per sensor</h2>
<div class="tabelvak">
<table>
<thead><tr><th>sensor</th><th>1</th><th>2</th><th>3</th><th>4</th><th>5</th><th>6</th><th>7</th><th>8</th></tr></thead>
<tbody>
<tr><td>nu</td></tr>
<tr><td>wit</td></tr>
<tr><td>zwart</td></tr>
<tr><td>0–1000</td></tr>
</tbody>
</table>
</div>
<p class="uitleg">"nu" is de gemeten reflectie: hoog op wit, laag op zwart. Ligt "nu" op zwart niet ver onder "wit", kalibreer dan opnieuw of controleer de sensorhoogte (3 mm).</p>
<div class="keuze"><span>Sensorvolgorde omdraaien (sensor 1 zit rechts)</span><label class="schakel"><input type="checkbox" data-invert="sensor" aria-label="Sensorvolgorde omdraaien"><span></span></label></div>
</section>
<section id="tab-parameters" role="tabpanel" hidden>
<div id="groepen"></div>
<h2>Instellingen</h2>
<div class="knoppen">
<button class="knop" data-cmd="load" data-ok="Bewaarde instellingen geladen" data-herlaad>Bewaarde laden</button>
<button class="knop gevaar" id="standaard">Standaardwaarden</button>
</div>
<p class="uitleg">Standaardwaarden zijn het resultaat van de simulatie. De kalibratie blijft behouden.</p>
</section>
<section id="tab-test" role="tabpanel" hidden>
<h2>Motortest</h2>
<p class="uitleg">Zet de robot op een doosje, wielen in de lucht.</p>
<div class="motor">
<div class="rij"><span>vermogen</span><input type="range" id="duty" min="-1" max="1" step="0.05" value="0.3" aria-label="Vermogen"><strong class="num" id="dutytekst">30 %</strong></div>
<div class="knoppen" style="margin-top:10px">
<button class="knop" id="motorl">Linkerwiel 0,5 s</button>
<button class="knop" id="motorr">Rechterwiel 0,5 s</button>
</div>
<p class="uitleg num" id="encoders">encoders –</p>
</div>
<h2>Richting omdraaien</h2>
<p class="uitleg">Draait een wiel achteruit of telt een encoder negatief bij vooruit? Zet hier de schakelaar om in plaats van te hersolderen.</p>
<div class="keuzes">
<div class="keuze"><span>Motor links</span><label class="schakel"><input type="checkbox" data-invert="motorl" aria-label="Motor links omdraaien"><span></span></label></div>
<div class="keuze"><span>Motor rechts</span><label class="schakel"><input type="checkbox" data-invert="motorr" aria-label="Motor rechts omdraaien"><span></span></label></div>
<div class="keuze"><span>Encoder links</span><label class="schakel"><input type="checkbox" data-invert="encl" aria-label="Encoder links omdraaien"><span></span></label></div>
<div class="keuze"><span>Encoder rechts</span><label class="schakel"><input type="checkbox" data-invert="encr" aria-label="Encoder rechts omdraaien"><span></span></label></div>
</div>
<h2>Commando's</h2>
<form class="terminal" id="terminal">
<input id="commando" placeholder="bv. get kp of help" autocapitalize="none" autocomplete="off" spellcheck="false" aria-label="Commando">
<button class="knop" type="submit">Sturen</button>
</form>
<pre id="log" aria-live="polite"></pre>
</section>
</main>
<div class="rijbalk" id="rijbalk">
<button id="start">START</button>
<button id="stop">STOP</button>
</div>
<div id="melding" role="status"></div>
<script>
"use strict";
const $ = (s, el = document) => el.querySelector(s);
const $$ = (s, el = document) => [...el.querySelectorAll(s)];
const GROEPEN = [
["Lijnregeling (PID)", ["kp", "ki", "kd", "dfilter"]],
["Snelheid", ["vbocht", "vrecht", "erecht", "ebocht", "drem", "tboost", "aboost"]],
["Wielsnelheid (encoders)", ["enc", "kpv", "kiv", "vpervolt"]],
["Sensor", ["drempel", "leddiff"]],
["Basis en veiligheid", ["cycle", "debug", "vbatmin"]],
];
const SNEL = ["vbocht", "vrecht", "kp", "kd"];
const SCHUIF = {
kp: [0, 0.1], ki: [0, 0.2], kd: [0, 0.01], dfilter: [0.01, 1],
vbocht: [0, 2], vrecht: [0, 3], erecht: [0, 20], ebocht: [0, 40], drem: [0, 600], tboost: [0, 1], aboost: [0, 20],
kpv: [0, 3], kiv: [0, 30], vpervolt: [0.1, 1], drempel: [0, 1000], cycle: [500, 5000], vbatmin: [6, 7.4],
};
const AAN_UIT = new Set(["debug", "enc", "leddiff"]);
const TOESTAND = ["stil", "rijdt", "kalibreert"];
let params = {};
let laatsteStatus = null;
async function api(pad) {
const r = await fetch(pad, { cache: "no-store" });
if (!r.ok) throw new Error(r.status + " " + r.statusText);
return r;
}
async function commando(tekst) {
log("> " + tekst);
const r = await api("/api/cmd?c=" + encodeURIComponent(tekst));
const antwoord = (await r.text()).trim();
if (antwoord) log(antwoord);
return antwoord;
}
let meldTimer;
function meld(tekst, fout = false) {
const m = $("#melding");
m.textContent = tekst;
m.classList.toggle("fout", fout);
m.classList.add("toon");
clearTimeout(meldTimer);
meldTimer = setTimeout(() => m.classList.remove("toon"), 2200);
}
function log(t) {
const l = $("#log");
l.textContent += t + "\n";
l.scrollTop = l.scrollHeight;
}
const sensorEl = [];
for (let i = 0; i < 8; i++) {
const s = document.createElement("div");
s.className = "sensor";
s.innerHTML = "<i></i><b>" + (i + 1) + "</b>";
$("#sensoren").append(s);
sensorEl.push(s.firstChild);
}
const rijen = $$(".tabelvak tbody tr");
for (const rij of rijen) for (let i = 0; i < 8; i++) rij.append(document.createElement("td"));
function toonStatus(s) {
laatsteStatus = s;
for (let i = 0; i < 8; i++) sensorEl[i].style.height = (s.norm[i] / 10) + "%";
const lijn = $("#lijn");
lijn.classList.toggle("kwijt", !s.lijn);
const pct = 50 - (s.pos / 33.3) * 37.5;
lijn.style.left = Math.max(-10, Math.min(110, pct)) + "%";
$("#positie").textContent = s.lijn ? "positie " + s.pos.toFixed(1) + " mm" : "lijn kwijt";
$("#lijnstatus").textContent = s.kruis ? "kruispunt" : (s.lijn ? "lijn gezien" : "geen lijn");
const laag = s.vbat < s.vmin;
const b = $("#batterij");
b.textContent = s.vbat.toFixed(2) + " V";
b.classList.toggle("laag", laag);
$("#vbat").textContent = s.vbat.toFixed(2) + " V";
$("#toestand").textContent = TOESTAND[s.t] || "–";
$("#vl").textContent = s.vl.toFixed(2) + " m/s";
$("#vr").textContent = s.vr.toFixed(2) + " m/s";
$("#cyclus").textContent = s.cyc + " µs";
$("#rekentijd").textContent = s.cycmax + " µs";
$("#encoders").textContent = "encoders: links " + s.encl + ", rechts " + s.encr;
$("#rijbalk").classList.toggle("rijdt", s.t === 1);
$("#kalstop").disabled = s.t !== 2;
$("#kalstart").disabled = s.t === 2;
const waarden = [s.refl, s.kw, s.kz, s.norm];
rijen.forEach((rij, r) => waarden[r].forEach((v, i) => rij.cells[i + 1].textContent = Math.round(v)));
$$("[data-invert]").forEach(c => { if (document.activeElement !== c) c.checked = !!s.inv[c.dataset.invert]; });
}
let fouten = 0;
async function peil() {
try {
const s = await (await api("/api/status")).json();
toonStatus(s);
fouten = 0;
zetVerbinding(true);
} catch (e) {
if (++fouten > 2) zetVerbinding(false);
}
setTimeout(peil, document.hidden ? 2000 : 250);
}
function zetVerbinding(ok) {
$("#verbinding").className = "chip " + (ok ? "ok" : "weg");
$("#verbindingtekst").textContent = ok ? "verbonden" : "geen verbinding";
$("#offline").hidden = ok;
}
function schuifBereik(p) {
const [lo, hi] = SCHUIF[p.n] || [p.min, p.max];
return [Math.max(p.min, Math.min(lo, p.v)), Math.min(p.max, Math.max(hi, p.v))];
}
function stapVoor(lo, hi) {
const bereik = hi - lo;
return bereik <= 0.02 ? 0.00005 : bereik <= 0.2 ? 0.0005 : bereik <= 2 ? 0.01 : bereik <= 20 ? 0.1 : bereik <= 200 ? 1 : 10;
}
function maakParam(p) {
const el = document.createElement("div");
el.className = "param";
el.dataset.naam = p.n;
const id = "p-" + p.n;
if (AAN_UIT.has(p.n)) {
el.innerHTML = `<div class="rij"><label for="${id}">${p.n}<small>${p.u}</small></label>
<span class="schakel"><input type="checkbox" id="${id}"><span></span></span></div>`;
const c = $("input", el);
c.checked = p.v > 0.5;
c.addEventListener("change", () => zetParam(p.n, c.checked ? 1 : 0, el));
return el;
}
const [lo, hi] = schuifBereik(p);
el.innerHTML = `<div class="rij"><label for="${id}">${p.n}<small>${p.u}</small></label>
<input type="number" id="${id}" inputmode="decimal" min="${p.min}" max="${p.max}" step="any"></div>
<input type="range" min="${lo}" max="${hi}" step="${stapVoor(lo, hi)}" aria-label="${p.n}">`;
const getal = $("input[type=number]", el), schuif = $("input[type=range]", el);
getal.value = p.v; schuif.value = p.v;
let t;
schuif.addEventListener("input", () => {
getal.value = schuif.value;
clearTimeout(t);
t = setTimeout(() => zetParam(p.n, schuif.value, el), 250);
});
getal.addEventListener("change", () => { schuif.value = getal.value; zetParam(p.n, getal.value, el); });
return el;
}
async function zetParam(naam, waarde, el) {
try {
const antwoord = await commando("set " + naam + " " + waarde);
const m = antwoord.match(/=\s*(-?[\d.e+-]+)/);
if (!m) throw new Error(antwoord);
const echt = parseFloat(m[1]);
params[naam].v = echt;
$$('.param[data-naam="' + naam + '"]').forEach(e => {
const g = $("input[type=number]", e), s = $("input[type=range]", e), c = $("input[type=checkbox]", e);
if (g && e !== el) g.value = echt; else if (g && parseFloat(g.value) !== echt) g.value = echt;
if (s) s.value = echt;
if (c) c.checked = echt > 0.5;
e.classList.remove("fout"); e.classList.add("bewaard");
setTimeout(() => e.classList.remove("bewaard"), 900);
});
} catch (e) {
el.classList.add("fout");
meld("Niet ingesteld: " + e.message, true);
}
}
async function laadParams() {
try {
const lijst = (await (await api("/api/params")).json()).p;
params = Object.fromEntries(lijst.map(p => [p.n, p]));
const doel = $("#groepen");
doel.innerHTML = "";
const gebruikt = new Set();
for (const [titel, namen] of GROEPEN) {
const h = document.createElement("h2"); h.textContent = titel;
const g = document.createElement("div"); g.className = "groep";
for (const n of namen) if (params[n]) { g.append(maakParam(params[n])); gebruikt.add(n); }
doel.append(h, g);
}
const rest = lijst.filter(p => !gebruikt.has(p.n));
if (rest.length) {
const h = document.createElement("h2"); h.textContent = "Overige";
const g = document.createElement("div"); g.className = "groep";
rest.forEach(p => g.append(maakParam(p)));
doel.append(h, g);
}
const snel = $("#snel"); snel.innerHTML = "";
SNEL.forEach(n => params[n] && snel.append(maakParam(params[n])));
} catch (e) {
setTimeout(laadParams, 1500);
}
}
$$("nav button").forEach(b => b.addEventListener("click", () => {
$$("nav button").forEach(x => x.setAttribute("aria-selected", x === b));
$$("main section").forEach(s => s.hidden = s.id !== "tab-" + b.dataset.tab);
}));
async function knop(tekst, ok) {
try { const a = await commando(tekst); meld(ok || a || "ok"); return a; }
catch (e) { meld("Geen antwoord van de robot", true); }
}
$("#start").addEventListener("click", async () => {
const a = await knop("start", "Gestart");
if (a && /laag/.test(a)) meld("Batterij te laag om te starten", true);
});
$("#stop").addEventListener("click", () => knop("stop", "Gestopt"));
$("#kalstart").addEventListener("click", () => knop("cal", "Schuif de robot over de lijn"));
$("#kalstop").addEventListener("click", () => knop("cal stop", "Kalibratie bewaard"));
$$("[data-cmd]").forEach(b => b.addEventListener("click", async () => {
await knop(b.dataset.cmd, b.dataset.ok);
if (b.hasAttribute("data-herlaad")) laadParams();
}));
$$("[data-invert]").forEach(c => c.addEventListener("change", async () => {
const nu = laatsteStatus ? !!laatsteStatus.inv[c.dataset.invert] : !c.checked;
if (nu !== c.checked) await knop("invert " + c.dataset.invert, "Omgedraaid en bewaard");
}));
let bevestig = 0;
$("#standaard").addEventListener("click", async e => {
const b = e.currentTarget;
if (Date.now() - bevestig > 3000) {
bevestig = Date.now();
b.textContent = "Tik nog eens om te bevestigen";
setTimeout(() => b.textContent = "Standaardwaarden", 3000);
return;
}
bevestig = 0;
b.textContent = "Standaardwaarden";
await knop("reset", "Standaardwaarden gezet");
await commando("save");
laadParams();
});
$("#duty").addEventListener("input", e => $("#dutytekst").textContent = Math.round(e.target.value * 100) + " %");
$("#motorl").addEventListener("click", () => knop("motor l " + $("#duty").value + " 500", "Linkerwiel getest"));
$("#motorr").addEventListener("click", () => knop("motor r " + $("#duty").value + " 500", "Rechterwiel getest"));
$("#terminal").addEventListener("submit", async e => {
e.preventDefault();
const c = $("#commando").value.trim();
if (!c) return;
$("#commando").value = "";
try { await commando(c); } catch { log("geen antwoord"); }
});
laadParams();
peil();
</script>
</body>
</html>)rawpagina";
