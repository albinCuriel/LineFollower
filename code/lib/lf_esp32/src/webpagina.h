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
.presets { display: grid; grid-template-columns: repeat(3, 1fr); gap: 6px; }
.presets .knop { padding: 10px 2px; line-height: 1.15; font-size: 15px; }
.presets .knop small { display: block; font-size: 11px; opacity: .75; font-weight: 400; }
.presets .knop.actief { outline: 3px solid #f5c400; outline-offset: -3px; }
.stappen .knop { margin-top: 8px; }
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
position: fixed; left: 0; right: 0; bottom: 0; z-index: 6; display: grid; grid-template-columns: 1fr 1fr auto; gap: 10px;
padding: 10px 16px calc(10px + env(safe-area-inset-bottom)); background: rgba(31,42,51,.96);
border-top: 1px solid var(--rand);
}
.rijbalk button { border: 0; border-radius: 14px; padding: 16px; font-size: 19px; font-weight: 750; letter-spacing: .02em; }
#start { background: var(--geel); color: #1b1300; }
#stop { background: var(--rood); color: #fff; }
#klaar { background: #555; color: #fff; font-size: 15px; padding: 16px 12px; }
.rijbalk.rijdt #start { opacity: .4; }
#melding {
position: fixed; left: 16px; right: 16px; bottom: calc(92px + env(safe-area-inset-bottom)); z-index: 7;
background: #eceff1; color: #102027; border-radius: var(--r); padding: 10px 14px; font-size: 15px;
transform: translateY(12px); opacity: 0; transition: opacity .18s, transform .18s; pointer-events: none;
}
#melding.toon { opacity: 1; transform: none; }
#melding.fout { background: #ffcdd2; color: #4a0000; }
.rondevak { background: var(--paneel); border-radius: var(--r); padding: 12px 14px; margin-top: 8px; }
.rondekop { display: flex; justify-content: space-between; align-items: baseline; gap: 8px; }
.rondekop b { font-weight: 650; }
.rondekop span { color: var(--zacht); font-size: 14px; }
.rondetijden { display: grid; grid-template-columns: repeat(3, 1fr); gap: 8px; margin-top: 10px; }
.rondetijden span { display: block; color: var(--zacht); font-size: 13px; }
.rondetijden strong { font-size: 20px; font-weight: 600; }
.rondevak p { margin: 8px 0 0; font-size: 14px; color: var(--zacht); }
.rondetabel { overflow-x: auto; margin: 8px -4px 10px; }
.drietoer { display: grid; gap: 6px; margin-top: 8px; }
.drietoer div { display: flex; justify-content: space-between; gap: 8px; background: rgba(245,196,0,.10); border-radius: 8px; padding: 8px 10px; }
.drietoer span { color: var(--zacht); font-size: 14px; }
.drietoer strong { font-size: 15px; text-align: right; }
.rondetabel table { font-size: 13px; }
.rondetabel th, .rondetabel td { padding: 5px 4px; white-space: nowrap; }
.rondetabel tr.beste td { color: #81c784; font-weight: 600; }
.rondetabel tr:last-child td { border-bottom: 0; }
#rondetekst { width: 100%; height: 120px; margin-top: 8px; background: var(--werkblad); border: 1px solid var(--rand); border-radius: 8px; font: 12px/1.4 ui-monospace, monospace; color: var(--tekst); padding: 8px; white-space: pre; overflow: auto; }
#rondetekst[hidden] { display: none; }
.herstart { cursor: pointer; }
.sneller { color: #81c784 !important; }
.trager { color: #ef9a9a !important; }
.sluier {
position: fixed; inset: 0; z-index: 8; background: rgba(10,15,20,.62);
display: flex; align-items: flex-end; justify-content: center;
padding: 16px 12px calc(12px + env(safe-area-inset-bottom));
}
.sluier[hidden] { display: none; }
.blad {
width: 100%; max-width: 440px; background: var(--paneel); border: 1px solid var(--rand); border-radius: 16px;
padding: 18px 16px 6px; box-shadow: 0 12px 40px rgba(0,0,0,.45); animation: blad-in .18s ease-out;
}
@keyframes blad-in { from { opacity: 0; transform: translateY(16px); } }
.blad h2 { margin: 0 0 6px; font-size: 19px; }
.blad p { margin: 0 0 16px; color: var(--zacht); font-size: 15px; }
.besliskeuze { display: flex; flex-direction: column; gap: 10px; }
.besliskeuze .knop { padding: 16px 12px; font-size: 18px; border-radius: 14px; }
.besliskeuze .knop.hoofd { order: -1; background: var(--geel); border-color: var(--geel); color: #1b1300; }
.later { display: block; width: 100%; margin-top: 4px; background: none; border: 0; color: var(--zacht); padding: 12px; font-size: 15px; }
.offline { margin: 12px 16px 0; background: #4a2323; color: #ffd7d4; border-radius: var(--r); padding: 10px 14px; font-size: 14px; }
@media (min-width: 720px) { body { max-width: 720px; margin: 0 auto; } .rijbalk { max-width: 720px; margin: 0 auto; } .sluier { align-items: center; } }
@media (prefers-reduced-motion: reduce) { * { transition: none !important; animation: none !important; } }
</style>
</head>
<body>
<header>
<h1>Linefollower</h1>
<span class="chip" id="verbinding"><span class="punt"></span><span id="verbindingtekst">verbinden</span></span>
<span class="chip num" id="batterij">– V</span>
</header>
<div class="offline" id="offline" hidden>Geen antwoord van de robot. Is je gsm verbonden met het wifinetwerk <b>linefollower</b>? Staat de robot aan?</div>
<div class="offline herstart" id="herstart" role="alert" hidden></div>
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
<h2>Snelheid kiezen</h2>
<p class="uitleg">Begin bij 2 (1 als hij nog twijfelt) en rij eerst 3 volle toeren (dat is het minimum). Daarna 3, en vanaf daar telkens Sneller +10 % (kp/kd blijven staan). Vliegt hij uit de bocht: terug naar de vorige stap.</p>
<div class="presets" id="presets"></div>
<div class="knoppen" style="margin-top:8px">
<button class="knop" id="trager">Trager −10 %</button>
<button class="knop" id="sneller">Sneller +10 %</button>
</div>
<p class="uitleg num" id="presetinfo">bocht – · recht –</p>
<div class="keuze"><span>Autotune: snelheid +3 % per foutloze ronde, kp/kd stelt hij mee bij</span><label class="schakel"><input type="checkbox" id="asknop" aria-label="Autosnel"><span></span></label></div>
<div class="keuze"><span>Leerstand (kaart, experimenteel)</span><label class="schakel"><input type="checkbox" id="leerknop" aria-label="Leerstand"><span></span></label></div>
<p class="uitleg">Maar één van beide tegelijk. Autosnel: lijn kwijt = terug naar de laatste goede snelheid, daarna START.</p>
<div class="rondevak" id="ronde" hidden aria-live="polite">
<div class="rondekop"><b id="rfase">–</b><span class="num" id="rnr">ronde –</span></div>
<div class="rondetijden">
<div><span>laatste</span><strong class="num" id="rlaatste">–</strong></div>
<div><span>vorige</span><strong class="num" id="rvorige">–</strong></div>
<div><span>beste</span><strong class="num" id="rbeste">–</strong></div>
</div>
<p class="num"><span id="rverschil">verschil met vorige –</span> · <span id="rlengte">baan –</span></p>
</div>
<h2>Rondetijden</h2>
<div class="rondevak" aria-live="polite">
<div class="rondekop"><b class="num" id="rtlaatste">laatste –</b><span class="num" id="rtbeste">beste –</span></div>
<div class="drietoer" id="drietoer" hidden>
<div><span>laatste 3 toeren</span><strong class="num" id="d3laatste">–</strong></div>
<div><span>beste 3 na elkaar</span><strong class="num" id="d3beste">–</strong></div>
</div>
<div class="rondetabel" id="rondetabel" hidden>
<table>
<thead><tr><th>nr</th><th>tijd s</th><th>m/s</th><th>vbo/vre</th><th>kp</th><th>kd</th><th>V</th></tr></thead>
<tbody id="rondelijst"></tbody>
</table>
</div>
<p id="rondeleeg">Nog geen rondes. Hij meet ze vanzelf bij elk kruispunt (kruisronde = doorgangen per ronde).</p>
<div class="knoppen" style="margin-top:10px">
<button class="knop" id="rkopieer">Kopieer</button>
<button class="knop gevaar" id="rwis">Wis</button>
</div>
<textarea id="rondetekst" readonly hidden aria-label="Rondetijden als tekst"></textarea>
</div>
<h2>Snel bijstellen</h2>
<div class="groep" id="snel"></div>
<p class="uitleg">Elke wijziging wordt meteen bewaard in de robot. Tijdens het rijden gebeurt dat zodra hij stopt.</p>
</section>
<section id="tab-kalibratie" role="tabpanel" hidden>
<h2>Kalibreren op de baan (aanrader)</h2>
<ol class="stappen">
<li>Zet de robot plat met <b>alle 8 sensoren op het zwarte vlak</b> (of zwarte tape). <button class="knop donker vol" data-cmd="calibrate black" data-ok="Zwart bewaard">1 · Zwart meten</button></li>
<li>Zet hem daarna met <b>alle sensoren op het witte papier</b> van de baan. <button class="knop licht vol" data-cmd="calibrate white" data-ok="Wit bewaard">2 · Wit meten</button></li>
<li>Zet hem met de lijn onder het midden. Alleen de middelste balkjes mogen nu vol staan, de rest leeg.</li>
</ol>
<p class="uitleg">Robot niet optillen tijdens het meten. Elke meting neemt het gemiddelde van 64 metingen en wordt meteen bewaard.</p>
<h2>Geen zwart vlak? Lijn onder het midden</h2>
<p class="uitleg">Eerst wit meten (stap 2 hierboven). Zet daarna de lijn precies onder sensor 4-5 en tik hieronder. Hij meet hoe donker de lijn is ten opzichte van wit.</p>
<button class="knop vol" data-cmd="calibrate line" data-ok="Lijn bewaard">Lijn meten</button>
<h2>Of: vegen over de lijn</h2>
<ol class="stappen">
<li><button class="knop vol" id="kalstart">Kalibratie starten</button></li>
<li>Schuif de robot een paar keer langzaam dwars over de lijn, plat op het papier, tot elke sensor wit en zwart gezien heeft.</li>
<li><button class="knop vol" id="kalstop" disabled>Kalibratie klaar</button></li>
</ol>
<h2>Meetwaarden per sensor</h2>
<div class="tabelvak" id="sensortabel">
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
<p class="uitleg">Standaardwaarden = snelheid 1 (veilig, getest op de echte robot). De kalibratie blijft behouden.</p>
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
<button id="klaar" title="Definitief stoppen: autotune past niets aan">KLAAR</button>
</div>
<div id="melding" role="status"></div>
<div class="sluier" id="beslis" hidden>
<div class="blad" role="dialog" aria-modal="true" aria-labelledby="beslistitel" aria-describedby="beslisuitleg">
<h2 id="beslistitel">Je stopte hem</h2>
<p id="beslisuitleg"></p>
<div class="besliskeuze">
<button class="knop" id="bgoed">Bewaren</button>
<button class="knop" id="bfout">Hij deed het fout</button>
</div>
<button class="later" id="blater">Later beslissen</button>
</div>
</div>
<script>
"use strict";
const $ = (s, el = document) => el.querySelector(s);
const $$ = (s, el = document) => [...el.querySelectorAll(s)];
const GROEPEN = [
["Lijnregeling (PID)", ["kp", "ki", "kd", "dfilter"]],
["Snelheid", ["vbocht", "vrecht", "erecht", "ebocht", "drem", "tboost", "aboost"]],
["Wielsnelheid (encoders)", ["enc", "kpv", "kiv", "vpervolt"]],
["Sensor", ["drempel", "achtergrond", "leddiff", "ledwacht"]],
["Leerstand (pas na 3 geslaagde toeren)", ["leer", "arem", "leerstap", "leermax"]],
["Basis en veiligheid", ["cycle", "debug", "vbatmin"]],
["Rondetijden + autosnel", ["kruisronde", "autosnel", "baanlengte"]],
];
const GEHEEL = new Set(["kruisronde"]);   // enkel hele getallen
const SNEL = ["vbocht", "vrecht", "kp", "kd"];
const SCHUIF = {
kp: [0, 0.1], ki: [0, 0.2], kd: [0, 0.01], dfilter: [0.01, 1],
vbocht: [0, 2], vrecht: [0, 3], erecht: [0, 20], ebocht: [0, 40], drem: [0, 600], tboost: [0, 1], aboost: [0, 20],
kpv: [0, 3], kiv: [0, 30], vpervolt: [0.1, 1], drempel: [0, 1000], cycle: [500, 5000], vbatmin: [6, 7.4],
ledwacht: [100, 1500], arem: [0.5, 15], leerstap: [0.005, 0.2], leermax: [0.3, 4], kruisronde: [0, 10], autosnel: [0, 0.1], baanlengte: [0, 8],
};
const UITLEG = {
kp: "Hoger: stuurt harder terug naar de lijn, maar te hoog = zigzaggen. Lager: rustiger, maar vliegt uit de bocht. Begin hiermee.",
ki: "Hoger: werkt weg dat hij steeds een beetje naast de lijn rijdt. Te hoog = traag heen en weer slingeren. Meestal klein of 0.",
kd: "Hoger: dempt het zigzaggen. Te hoog = schokkerig en nerveus. Lager: meer slingeren. Verhoog als kp slingert.",
dfilter: "1 = geen filter (snel, meer ruis). Lager = gladder maar trager. Verlaag als kd schokkerig maakt.",
vbocht: "Snelheid in bochten (m/s). Hoger: sneller rond, maar vliegt eruit. Verhoog pas als hij stabiel rijdt.",
vrecht: "Snelheid op rechte stukken (m/s). Hoger: sneller rechtdoor. Moet hoger of gelijk aan vbocht zijn.",
erecht: "Lijn binnen deze afstand (mm) van het midden = rechtdoor, dan mag hij naar vrecht. Hoger: ook in flauwe bochten snel.",
ebocht: "Lijn verder dan dit (mm) van het midden = bocht, meteen terug naar vbocht. Lager: remt vroeger.",
drem: "Remmen als de lijn sneller wegschuift dan dit (mm/s). Lager: remt vroeger voor een bocht. Hoger: remt later.",
tboost: "Zoveel seconden rechtdoor voor hij naar vrecht versnelt. Lager: sneller gas geven. Hoger: voorzichtiger.",
aboost: "Versnelling (m/s²). Hoger: trekt harder op. NIET op 0: dan rijdt hij niet vooruit (draait ter plaatse).",
enc: "Aan: snelheid per wiel geregeld met de encoders (nauwkeuriger). Uit: alleen een vaste duty per volt.",
kpv: "Hoger: wielen halen hun snelheid sneller. Te hoog = wielen trillen of piepen. Lager: trager reageren.",
kiv: "Hoger: werkt snelheidsverschil tussen de wielen sneller weg. Te hoog = schokken bij optrekken.",
vpervolt: "Hoeveel m/s een wiel haalt per volt. Rijdt hij sneller dan ingesteld, verhoog. Trager, verlaag.",
drempel: "Onder deze waarde (0-1000) ziet een sensor wit. Hoger: minder gevoelig voor vlekken. Lager: ziet een vage lijn beter.",
leddiff: "Aan: meet met IR-leds aan en uit, licht in het lokaal valt weg. Laat dit aan.",
leer: "Aan: de eerste ronde rijdt hij rustig en onthoudt hij de baan. Daarna weet hij waar de bochten komen, remt hij op tijd en wordt hij na elke ronde zonder fouten wat sneller. Zet pas aan als hij met snelheid 1-2 betrouwbaar rondrijdt. Uit = vaste snelheid.",
arem: "Hoe hard hij mag remmen voor een bocht (m/s²). Hoger: remt later en korter, agressiever, maar komt sneller te snel in de bocht. Lager: remt vroeger en rustiger. 2 is een veilige start.",
leerstap: "Hoeveel sneller na een ronde zonder fouten (0,03 = 3 %). Lijn kwijt = evenveel trager in de bochten. Hoger: leert sneller maar ruwer.",
leermax: "Plafond: nooit sneller dan dit (m/s), ook niet rechtdoor. Zo kan de leerstand nooit doorslaan.",
autosnel: "Autotune (leerstand uit). Foutloze ronde (lijn nooit kwijt, binnen 35 mm): zoveel sneller (0,03 = 3 %), kp iets mee omhoog, kd iets omlaag. Uit de bocht gedreven: kp +5 %. Slingert meer dan vorige ronde: kd +8 %. Uit de baan (lijn kwijt of STOP) op een plek die hij kent: daar wordt een gevarenzone (trager), elders blijft de snelheid; telnet: zones. Plek onbekend: overal terug naar de laatste goede snelheid + kp/kd. KLAAR = definitief stoppen. 0 = uit.",
baanlengte: "Echte lengte van het parcours in meter, uit de pdf: parcours 1 = 4.144, parcours 2 = 4.018, parcours 3 = 6.396. Hiermee rekent hij m/s en punten (zoals de docent). 0 = de encoders gebruiken (minder juist).",
achtergrond: "Aan: trekt de papierkleur (wat de sensoren zonder lijn zien) af. Helpt op ongelijk of grijzig papier. Rijdt hij op een strakke zwarte tapebaan slechter, zet het dan uit.",
ledwacht: "Wachttijd na leds schakelen (µs). Te laag = sensor 1 meet niets. Hoger is betrouwbaarder maar trager. 400 is goed.",
cycle: "Regelcyclus (µs). Lager = vaker bijsturen. Niet lager dan wat de robot haalt (zie debug).",
debug: "Aan: stuurt meetwaarden door voor grafieken. Laat uit tijdens wedstrijd.",
vbatmin: "Onder deze batterijspanning stopt hij (beschermt de LiPo). Niet lager dan 6,6 V.",
kruisronde: "Hoeveel keer hij per ronde over een kruispunt rijdt. Baan met 1 kruispunt (een 8): 2. Meer kruispunten: tel de doorgangen in 1 ronde. 0 = rondetijden uit.",
};
const AAN_UIT = new Set(["debug", "enc", "leddiff", "achtergrond", "leer"]);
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
function meld(tekst, fout = false, ms = 2200) {
const m = $("#melding");
m.textContent = tekst;
m.classList.toggle("fout", fout);
m.classList.add("toon");
clearTimeout(meldTimer);
meldTimer = setTimeout(() => m.classList.remove("toon"), ms);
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
const rijen = $$("#sensortabel tbody tr");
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
if (s.leer !== undefined && document.activeElement !== $("#leerknop")) $("#leerknop").checked = !!s.leer;
if (s.vbo !== undefined) $("#presetinfo").textContent = "nu: bocht " + s.vbo.toFixed(2) + " m/s · recht " + s.vre.toFixed(2) + " m/s" + (s.leer ? " · LEERSTAND AAN" : "");
$("#kalstop").disabled = s.t !== 2;
$("#kalstart").disabled = s.t === 2;
toonRondes(s);
toonBeslis(s);
toonRondetijden(s);
toonMelding(s);
toonHerstart(s);
const waarden = [s.refl, s.kw, s.kz, s.norm];
rijen.forEach((rij, r) => waarden[r].forEach((v, i) => rij.cells[i + 1].textContent = Math.round(v)));
$$("[data-invert]").forEach(c => { if (document.activeElement !== c) c.checked = !!s.inv[c.dataset.invert]; });
}
const FASE = ["Verkennen: eerste ronde", "Ronde herkend", "Kaart klaar"];
const tijd = t => t > 0 ? t.toFixed(2) + " s" : "–";
function toonRondes(s) {
const vak = $("#ronde");
vak.hidden = !s.leer || s.mf === undefined;
if (vak.hidden) return;
$("#rfase").textContent = FASE[s.mf] || "–";
$("#rnr").textContent = s.mr > 0 ? "ronde " + s.mr : "nog geen ronde";
$("#rlaatste").textContent = tijd(s.mt);
$("#rvorige").textContent = tijd(s.mv);
$("#rbeste").textContent = tijd(s.mb);
const v = $("#rverschil");
v.classList.remove("sneller", "trager");
if (s.mt > 0 && s.mv > 0) {
const d = s.mt - s.mv;
if (Math.abs(d) < 0.005) v.textContent = "even snel als vorige";
else {
v.textContent = (d < 0 ? "−" : "+") + Math.abs(d).toFixed(2) + " s " + (d < 0 ? "sneller" : "trager");
v.classList.add(d < 0 ? "sneller" : "trager");
}
} else v.textContent = "verschil met vorige –";
$("#rlengte").textContent = s.ml > 0 ? "baan " + s.ml.toFixed(2) + " m" : "baan nog onbekend";
}
let beslistNr = -1;   // stop waarvoor al gekozen is (of 'later'): die popup niet opnieuw tonen
function toonBeslis(s) {
const el = $("#beslis");
const open = s.sv === 1 && s.sn !== beslistNr;
if (open && el.hidden) {
const lijn = s.sr === 2;
el.dataset.sn = s.sn;
$("#beslistitel").textContent = lijn ? "Hij verloor de lijn" : "Je stopte hem";
$("#beslisuitleg").textContent = lijn
? "Waarschijnlijk was hij hier te snel. Kies \"Hij deed het fout\": hij gaat terug naar zijn beste ronde en rijdt op deze plek voortaan trager. Lag het niet aan hem (iemand tilde hem op), kies dan Bewaren."
: "Ging alles goed? Dan bewaart hij wat hij nu kent en bouwt hij daarop verder. Ging het mis, dan gaat hij terug naar zijn beste ronde en rijdt hij op deze plek trager.";
$("#bfout").classList.toggle("hoofd", lijn);
$("#bgoed").classList.toggle("hoofd", !lijn);
el.hidden = false;
(lijn ? $("#bfout") : $("#bgoed")).focus();
} else if (!open && !el.hidden) el.hidden = true;
}
async function kies(cmd, ok) {
const el = $("#beslis");
beslistNr = +el.dataset.sn;
el.hidden = true;
const a = await knop(cmd, ok);
if (a === undefined) beslistNr = -1;   // geen antwoord: popup mag terugkomen
}
$("#bgoed").addEventListener("click", () => kies("kaart goed", "Bewaard: hij bouwt hierop verder"));
$("#bfout").addEventListener("click", () => kies("kaart fout", "Terug naar de beste ronde, hier trager"));
$("#blater").addEventListener("click", () => { beslistNr = +$("#beslis").dataset.sn; $("#beslis").hidden = true; });
document.addEventListener("keydown", e => { if (e.key === "Escape" && !$("#beslis").hidden) $("#blater").click(); });
let rondeData = [];      // rijen uit "rondes csv": {nr, t, len, v, vbo, vre, kp, ki, kd, vbat}
let rondeN = -1;         // aantal rondes waarvoor de tabel geladen is (s.ln)
function toonRondetijden(s) {
if (s.ln === undefined) return;
$("#rtlaatste").textContent = s.ln ? "laatste " + s.lt.toFixed(2) + " s" : "laatste –";
$("#rtbeste").textContent = s.ln ? "beste " + s.lb.toFixed(2) + " s · " + s.ln + (s.ln === 1 ? " ronde" : " rondes") : "beste –";
if (s.ln !== rondeN) laadRondes(s.ln);
}
async function laadRondes(n) {
rondeN = n;
try {
const regels = (await (await api("/api/cmd?c=" + encodeURIComponent("rondes csv"))).text()).trim().split("\n").slice(1);
rondeData = regels.filter(r => /^\d/.test(r)).map(r => {
const [nr, t, len, v, vbo, vre, kp, ki, kd, vbat] = r.split(",").map(Number);
return { nr, t, len, v, vbo, vre, kp, ki, kd, vbat };
});
} catch (e) { rondeN = -1; return; }   // volgende peiling opnieuw proberen
const beste = rondeData.length > 1 ? Math.min(...rondeData.map(r => r.t)) : -1;
$("#rondelijst").innerHTML = rondeData.slice(-8).reverse().map(r =>
`<tr${r.t === beste ? ' class="beste"' : ""}><td>${r.nr}</td><td>${r.t.toFixed(2)}</td><td>${r.v.toFixed(2)}</td><td>${r.vbo.toFixed(2)}/${r.vre.toFixed(2)}</td>` +
`<td>${r.kp.toFixed(3)}</td><td>${r.kd.toFixed(4)}</td><td>${r.vbat.toFixed(2)}</td></tr>`).join("");
toonDrieToeren();
$("#rondetabel").hidden = !rondeData.length;
$("#rondeleeg").hidden = !!rondeData.length;
if (params.kruisronde && params.kruisronde.v < 0.5) $("#rondeleeg").textContent = "Rondetijden staan uit (kruisronde = 0, tab Parameters).";
}
function drieToeren(r3) {
const bl = params.baanlengte ? params.baanlengte.v : 0;
const t = r3.reduce((a, r) => a + r.t, 0), m = bl > 0.5 ? 3 * bl : r3.reduce((a, r) => a + r.len, 0);
const v = t > 0 ? m / t : 0;
const pt = v > 0.3 ? Math.min(10, 16.8 * Math.pow(v - 0.3, 1.75)) : 0;
return { t, v, pt, nr: r3[0].nr };
}
function verdacht(r) {
const l = rondeData.map(x => x.len).sort((a, b) => a - b);
const med = l[Math.floor(l.length / 2)];
return med > 0 && Math.abs(r.len / med - 1) > 0.2;
}
function toonDrieToeren() {
const n = rondeData.length;
$("#drietoer").hidden = n < 3;
if (n < 3) return;
const tekst = d => d.t.toFixed(2) + " s · " + d.v.toFixed(2) + " m/s · " + d.pt.toFixed(1) + " pt";
const l3 = rondeData.slice(-3);
$("#d3laatste").textContent = tekst(drieToeren(l3)) + (l3.some(verdacht) ? " ⚠ telfout?" : "");
let best = null;
for (let i = 0; i + 3 <= n; i++) {
const r3 = rondeData.slice(i, i + 3);
if (r3[2].nr - r3[0].nr !== 2) continue;            // enkel 3 rondes echt na elkaar
if (r3.some(verdacht)) continue;                     // fout getelde ronde erin: niet als beste tonen
const d = drieToeren(r3);
if (!best || d.t < best.t) best = d;
}
$("#d3beste").textContent = best ? tekst(best) + " (vanaf ronde " + best.nr + ")" : "–";
}
function rondeTekst() {
const k = (x, d) => x.toFixed(d).replace(".", ",");
const kop = ["ronde", "tijd (s)", "lengte (m)", "gem. v (m/s)", "vbocht", "vrecht", "kp", "ki", "kd", "batterij (V)"].join("\t");
return [kop, ...rondeData.map(r => [r.nr, k(r.t, 3), k(r.len, 2), k(r.v, 2), k(r.vbo, 2), k(r.vre, 2),
k(r.kp, 4), k(r.ki, 4), k(r.kd, 4), k(r.vbat, 2)].join("\t"))].join("\n");
}
$("#rkopieer").addEventListener("click", () => {
if (!rondeData.length) { meld("Nog geen rondes om te kopiëren"); return; }
const tekst = rondeTekst(), vak = $("#rondetekst");
vak.value = tekst;
let ok = false;
vak.hidden = false;
vak.focus(); vak.select(); vak.setSelectionRange(0, tekst.length);
try { ok = document.execCommand("copy"); } catch (e) { ok = false; }
if (!ok && navigator.clipboard && window.isSecureContext) {
navigator.clipboard.writeText(tekst).then(() => { vak.hidden = true; meld("Rondetijden gekopieerd"); },
() => meld("Kopiëren lukte niet: selecteer de tekst en kopieer zelf", true, 4000));
return;
}
if (ok) { vak.hidden = true; meld("Rondetijden gekopieerd (" + rondeData.length + ")"); }
else meld("Kopiëren lukte niet: selecteer de tekst en kopieer zelf", true, 4000);
});
let wisBevestig = 0;
$("#rwis").addEventListener("click", async e => {
const b = e.currentTarget;
if (Date.now() - wisBevestig > 3000) {
wisBevestig = Date.now();
b.textContent = "Nog eens = wissen";
setTimeout(() => b.textContent = "Wis", 3000);
return;
}
wisBevestig = 0;
b.textContent = "Wis";
await knop("rondes wis", "Rondetijden gewist");
$("#rondetekst").hidden = true;
rondeN = -1;
});
let meldingNr = null;
function toonMelding(s) {
if (s.mn === undefined) return;
if (meldingNr !== null && s.mn !== meldingNr && s.msg) {
const fout = !/: (commando|knop)$/.test(s.msg);
meld(s.msg, fout, fout ? 6000 : 2200);
}
meldingNr = s.mn;
}
const RESETUITLEG = {
brownout: "brownout, de spanning zakte weg: batterij bijna leeg, slecht contact of storing van de motoren",
crash: "crash (fout in de firmware)", watchdog: "watchdog (firmware hing vast)", software: "software (nieuwe firmware of herstart)",
aanzetten: "aangezet", resetknop: "resetknop",
};
let upVorig = null;
function toonHerstart(s) {
if (s.up === undefined) return;
const herstart = upVorig === null ? (s.up < 30 && s.rst !== "aanzetten") : s.up < upVorig;
upVorig = s.up;
if (!herstart) return;
const el = $("#herstart");
el.textContent = "Robot is herstart (reden: " + (RESETUITLEG[s.rst] || s.rst) + "). Tik om te sluiten.";
el.hidden = false;
rondeN = -1;   // rondes staan in RAM: na een reset zijn ze weg
}
$("#herstart").addEventListener("click", e => e.currentTarget.hidden = true);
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
function uitlegVan(n) {
return UITLEG[n] ? `<p class="uitleg">${UITLEG[n]}</p>` : "";
}
function maakParam(p) {
const el = document.createElement("div");
el.className = "param";
el.dataset.naam = p.n;
const id = "p-" + p.n;
if (AAN_UIT.has(p.n)) {
el.innerHTML = `<div class="rij"><label for="${id}">${p.n}<small>${p.u}</small></label>
<span class="schakel"><input type="checkbox" id="${id}"><span></span></span></div>${uitlegVan(p.n)}`;
const c = $("input", el);
c.checked = p.v > 0.5;
c.addEventListener("change", () => zetParam(p.n, c.checked ? 1 : 0, el));
return el;
}
const [lo, hi] = schuifBereik(p);
const geheel = GEHEEL.has(p.n);
el.innerHTML = `<div class="rij"><label for="${id}">${p.n}<small>${p.u}</small></label>
<input type="number" id="${id}" inputmode="${geheel ? "numeric" : "decimal"}" min="${p.min}" max="${p.max}" step="${geheel ? 1 : "any"}"></div>
<input type="range" min="${lo}" max="${hi}" step="${geheel ? 1 : stapVoor(lo, hi)}" aria-label="${p.n}">${uitlegVan(p.n)}`;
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
if (params.autosnel && document.activeElement !== $("#asknop")) $("#asknop").checked = params.autosnel.v > 0;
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
else if (a && /geweigerd/.test(a)) meld(a, true, 6000);
});
$("#stop").addEventListener("click", () => knop("stop", "Gestopt = uit de baan (autotune past aan)"));
$("#klaar").addEventListener("click", () => knop("klaar", "Klaar: definitief gestopt"));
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
const PRESETS = [
{ naam: "1", sub: "±0,35", kp: 0.025, kd: 0.0020, vbocht: 0.30, vrecht: 0.40, ebocht: 15, erecht: 7.7, drem: 171, tboost: 0.15, aboost: 2 },
{ naam: "2", sub: "±0,5",  kp: 0.027, kd: 0.0020, vbocht: 0.45, vrecht: 0.65, ebocht: 15, erecht: 7.7, drem: 171, tboost: 0.15, aboost: 3 },
{ naam: "3", sub: "±0,65", kp: 0.028, kd: 0.0018, vbocht: 0.55, vrecht: 0.90, ebocht: 16, erecht: 7.7, drem: 171, tboost: 0.15, aboost: 4 },
];
async function zetVeel(waarden, melding) {
try {
for (const [n, v] of Object.entries(waarden)) await commando("set " + n + " " + v);
await commando("set ki 0");
await commando("save");
meld(melding);
} catch (e) { meld("Geen antwoord van de robot", true); }
await laadParams();
toonPresetInfo();
}
function toonPresetInfo() {
if (!params.vbocht) return;
const vb = params.vbocht.v, vr = params.vrecht.v;
const kp = params.kp ? params.kp.v : -1, kd = params.kd ? params.kd.v : -1;
const zelfde = q => Math.abs(q.vbocht - vb) < 0.005 && Math.abs(q.vrecht - vr) < 0.005 &&
Math.abs(q.kp - kp) < 0.0005 && Math.abs(q.kd - kd) < 0.00005;
$$("#presets .knop").forEach((b, i) => b.classList.toggle("actief", zelfde(PRESETS[i])));
}
function maakPresetKnoppen(lijst, doel, label) {
lijst.forEach(p => {
const b = document.createElement("button");
b.className = "knop";
b.innerHTML = p.naam + "<small>" + p.sub + " m/s</small>";
b.addEventListener("click", () => {
const { naam, sub, ...w } = p;
zetVeel(w, label + naam + " ingesteld en bewaard");
});
$(doel).append(b);
});
}
maakPresetKnoppen(PRESETS, "#presets", "Snelheid ");
function schaalSnelheid(f) {
if (!params.vbocht) return;
const r = x => Math.round(x * f * 100) / 100;
zetVeel({ vbocht: r(params.vbocht.v), vrecht: r(params.vrecht.v) }, f > 1 ? "10 % sneller, bewaard" : "10 % trager, bewaard");
}
$("#sneller").addEventListener("click", () => schaalSnelheid(1.1));
$("#leerknop").addEventListener("change", async e => {
if (e.target.checked) { try { await commando("set autosnel 0"); } catch (x) {} $("#asknop").checked = false; }
await knop("set leer " + (e.target.checked ? 1 : 0), e.target.checked ? "Leerstand aan (autosnel uit)" : "Leerstand uit");
laadParams();
});
$("#asknop").addEventListener("change", async e => {
if (e.target.checked) { try { await commando("set leer 0"); } catch (x) {} $("#leerknop").checked = false; }
await knop("set autosnel " + (e.target.checked ? "0.03" : "0"), e.target.checked ? "Autosnel aan (leerstand uit)" : "Autosnel uit");
try { await commando("save"); } catch (x) {}
laadParams();
});
$("#trager").addEventListener("click", () => schaalSnelheid(1 / 1.1));
laadParams().then(toonPresetInfo);
peil();
</script>
</body>
</html>)rawpagina";
