(() => {
  'use strict';
  const roadmap = document.getElementById('roadmap');
  if (!roadmap) return;
  const key = 'idatt2202.roadmap.v1';
  const boxes = [...roadmap.querySelectorAll('input[data-topic]:not(:disabled)')];
  const status = document.getElementById('roadmap-status');
  let saved = {};
  try { saved = JSON.parse(localStorage.getItem(key) || '{}') || {}; } catch (_) {}
  for (const box of boxes) box.checked = saved[box.dataset.topic] === true;

  function update() {
    const completed = boxes.filter(box => box.checked).length;
    const percent = boxes.length ? Math.round(completed / boxes.length * 100) : 0;
    document.getElementById('roadmap-percent').textContent = `${percent}% completed`;
    document.getElementById('roadmap-count').textContent = `${completed} completed · ${boxes.length - completed} remaining`;
    document.getElementById('roadmap-progress').value = percent;
    roadmap.querySelectorAll('.roadmap-block, .roadmap-group').forEach(section => {
      const members = [...section.querySelectorAll('input[data-topic]:not(:disabled)')];
      const done = members.filter(box => box.checked).length;
      const count = section.querySelector(section.classList.contains('roadmap-block') ? '.roadmap-block-count' : '.roadmap-group-count');
      count.textContent = `${done}/${members.length}`;
      section.classList.toggle('is-complete', members.length > 0 && done === members.length);
    });
    boxes.forEach(box => box.closest('.roadmap-item').classList.toggle('is-complete', box.checked));
    const next = boxes.find(box => !box.checked && box.closest('.roadmap-item').querySelector('a'));
    const button = document.getElementById('roadmap-continue');
    if (next) {
      button.href = next.closest('.roadmap-item').querySelector('a').href;
      button.removeAttribute('aria-disabled');
      button.querySelector('.continue-label').textContent = 'Continue Studying';
    } else {
      button.removeAttribute('href');
      button.setAttribute('aria-disabled', 'true');
      button.querySelector('.continue-label').textContent = 'No unfinished linked topics';
    }
  }
  roadmap.addEventListener('change', event => {
    const box = event.target;
    if (!(box instanceof HTMLInputElement) || !box.dataset.topic) return;
    saved[box.dataset.topic] = box.checked;
    try { localStorage.setItem(key, JSON.stringify(saved)); status.textContent = ''; }
    catch (_) { status.textContent = 'Progress could not be saved in this browser.'; }
    update();
  });
  document.getElementById('roadmap-reset').addEventListener('click', () => {
    if (!window.confirm('Reset all study roadmap progress on this browser?')) return;
    try { localStorage.removeItem(key); } catch (_) { status.textContent = 'Progress could not be cleared from this browser.'; return; }
    saved = {};
    boxes.forEach(box => { box.checked = false; });
    status.textContent = 'Roadmap progress reset.';
    update();
  });
  update();
})();
