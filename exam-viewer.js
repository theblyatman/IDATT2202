(() => {
  'use strict';
  const viewer = document.querySelector('.exam-viewer[data-pdf-available="true"]');
  if (!viewer) return;
  const year = viewer.dataset.examYear;
  if (!/^202[345]$/.test(year)) return;
  const url = `pdfs/${year}.pdf`;
  const controls = document.createElement('p');
  controls.className = 'exam-viewer-links';
  const open = document.createElement('a');
  open.href = url; open.target = '_blank'; open.rel = 'noopener';
  open.textContent = 'Open full PDF in a new tab';
  const download = document.createElement('a');
  download.href = url; download.download = ''; download.textContent = 'Download PDF';
  controls.append(open, download);
  const frame = document.createElement('iframe');
  frame.src = url; frame.title = `Autumn ${year} exam and suggested solutions`;
  viewer.replaceChildren(controls, frame);
})();
