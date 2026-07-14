// Temp_gpu.ino: starts at 35 °C, full at 60, stops at 32. A failed sensor means full speed.
import { clamp } from '../kit.js';
const START = 35, FULL = 60, STOP = 32, MIN_PCT = 30;

/** Fan speed in percent. running is the state after the last reading. */
export function fanPercent(celsius, running) {
  if (celsius >= START) running = true;
  if (celsius <= STOP) running = false;
  if (!running) return 0;
  return MIN_PCT + Math.floor(clamp((celsius - START) / (FULL - START), 0, 1) * (100 - MIN_PCT));
}

export default {
  speed: 1,
  note: 'Warm it past 35 °C, then cool it slowly. The fan keeps turning down to 32 °C, so it does not stutter.',
  controls: [
    { type: 'range', id: 'heat', label: 'Heatsink temperature', min: 20, max: 90, step: 0.5, value: 44, unit: '°C' },
    { type: 'switch', id: 'sensor', label: 'Temperature sensor connected', value: true },
  ],
  create: () => ({ fan: 0, top: '', bottom: '', next: 0, turn: 0 }),
  step(s, c, dt, now) {
    s.turn = (s.turn + s.fan * dt * 0.022) % 1;
    if (now < s.next) return;
    s.next = now + 1000;
    if (!c.sensor) { s.fan = 100; s.top = 'Check the LM35'; s.bottom = 'Fan 100%'; return; }
    s.fan = fanPercent(c.heat, s.fan > 0);
    s.top = `${c.heat.toFixed(1)}°C`;
    s.bottom = `Fan ${s.fan}%`;
  },
  outputs: (s) => [['Fan speed', `${s.fan}%`]],
  mount(stage, { lcd, el }, s) {
    const show = lcd(stage);
    const fan = fanPicture(el);
    stage.append(fan);
    return () => {
      show(s.top, s.bottom);
      fan.firstChild.style.rotate = `${s.turn}turn`;
      fan.setAttribute('aria-label', `Fan at ${s.fan} percent`);
    };
  },
};

export function fanPicture(el) {
  const blade = '<path d="M50 46C44 30 46 12 60 8c10 6 8 24-6 38z"/>';
  const fan = el('div', { className: 'fan', role: 'img' });
  fan.innerHTML = `<svg viewBox="0 0 100 100" aria-hidden="true">${[0, 1, 2, 3, 4].map((i) => `<g transform="rotate(${i * 72} 50 50)">${blade}</g>`).join('')}<circle cx="50" cy="50" r="9"/></svg>`;
  return fan;
}
