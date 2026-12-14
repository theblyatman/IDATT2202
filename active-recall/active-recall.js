(() => {
  'use strict';
  const root = new URL(document.querySelector('meta[name="quarto:offset"]')?.content || './', location.href);
  const relativePath = decodeURIComponent(location.pathname.slice(root.pathname.length)).replace(/\.html$/, '.qmd');
  if (!/^pensum\/(?:Operating Systems\/(?:0[1-9]|1[01])-[^/]+|C\/0[1-3]-[^/]+)\/[^/]+\.qmd$/.test(relativePath)) return;
  const main = document.querySelector('main.content');
  if (!main) return;
  const section = document.createElement('section');
  section.className = 'active-recall';
  section.setAttribute('aria-labelledby', 'active-recall-title');
  main.appendChild(section);
  const el = (tag, text, className) => {
    const node = document.createElement(tag);
    if (text !== undefined) node.textContent = text;
    if (className) node.className = className;
    return node;
  };
  // Build code blocks using text nodes only; question-bank content is never executed.
  const addQuestionText = (node, text) => {
    const parts = text.split(/```[^\n]*\n([\s\S]*?)```/g);
    parts.forEach((part, index) => {
      if (index % 2) {
        const pre = document.createElement('pre');
        const code = document.createElement('code');
        code.textContent = part.replace(/\n$/, '');
        pre.append(code);
        node.append(pre);
      } else node.append(document.createTextNode(part));
    });
  };
  const shuffle = items => {
    const copy = [...items];
    for (let i = copy.length - 1; i > 0; i--) {
      const j = Math.floor(Math.random() * (i + 1));
      [copy[i], copy[j]] = [copy[j], copy[i]];
    }
    return copy;
  };
  const button = (label, action, style = '') => {
    const b = el('button', label, `ar-button ${style}`); b.type = 'button'; b.addEventListener('click', action); return b;
  };
  const sourceLabel = q => ({original_exam: `Exam ${q.source.year} · Question ${q.source.question}`, original_quiz: `Course quiz ${q.source.quiz} · Question ${q.source.question}`, adapted_exercise: 'Adapted exercise', authored: 'Practice question'})[q.kind] || 'Practice question';
  fetch(new URL('active-recall/question-bank.json', root))
    .then(response => { if (!response.ok) throw new Error('Question bank unavailable'); return response.json(); })
    .then(bank => {
      const reviewed = new Map(bank.pilot.questions.map(q => [q.id, q]));
      const all = bank.questions.filter(q =>
        q.qmd_path === relativePath &&
        reviewed.has(q.id) &&
        q.include_in_default_practice === true &&
        q.answer_status !== 'needs_review' &&
        Array.isArray(q.correct_option_ids) &&
        q.correct_option_ids.length === 1 &&
        q.options.some(o => o.id === q.correct_option_ids[0])
      );
      if (!all.length) { section.remove(); return; }
      let queue, index, correct, missed;
      function start(items, moveFocus = true) { queue = shuffle(items); index = 0; correct = 0; missed = []; render(); if (moveFocus) section.querySelector('h2').focus(); }
      function heading() {
        section.replaceChildren();
        const h = el('h2', 'Active Recall'); h.id = 'active-recall-title'; h.tabIndex = -1; section.append(h);
      }
      function render() {
        heading();
        if (index === queue.length) {
          section.append(el('p', 'Quiz completed', 'ar-kicker'));
          section.append(el('p', `${correct} of ${queue.length} correct · ${Math.round(correct / queue.length * 100)}%`, 'ar-score'));
          const actions = el('div', undefined, 'ar-actions');
          actions.append(button('Restart quiz', () => start(all)));
          if (missed.length) actions.append(button('Retry incorrect', () => start(missed), 'ar-secondary'));
          section.append(actions); return;
        }
        const q = queue[index], review = reviewed.get(q.id);
        const top = el('div', undefined, 'ar-meta');
        top.append(el('span', `Question ${index + 1} of ${queue.length}`), el('span', sourceLabel(q)));
        section.append(top);
        const progress = el('progress'); progress.max = queue.length; progress.value = index; progress.setAttribute('aria-label', 'Quiz progress'); section.append(progress);
        const form = el('form');
        const group = el('fieldset');
        const legend = el('legend', undefined, 'ar-question');
        addQuestionText(legend, q.question);
        group.append(legend);
        for (const option of shuffle(q.options)) {
          const label = el('label', undefined, 'ar-option');
          const input = el('input'); input.type = 'radio'; input.name = 'ar-answer'; input.value = option.id;
          label.append(input, el('span', option.text)); group.append(label);
        }
        form.append(group);
        const feedback = el('div', undefined, 'ar-feedback'); feedback.setAttribute('aria-live', 'polite');
        const actions = el('div', undefined, 'ar-actions');
        const check = el('button', 'Check answer', 'ar-button'); check.type = 'submit'; actions.append(check);
        form.append(actions, feedback); section.append(form);
        let submitted = false;
        form.addEventListener('submit', event => {
          event.preventDefault();
          if (submitted) return;
          const selected = form.querySelector('input:checked');
          if (!selected) { feedback.textContent = 'Velg et svar før du sjekker.'; feedback.className = 'ar-feedback'; return; }
          submitted = true;
          const isCorrect = selected.value === q.correct_option_ids[0];
          if (isCorrect) correct++; else missed.push(q);
          group.disabled = true; check.remove();
          const answer = q.options.find(o => o.id === q.correct_option_ids[0]);
          feedback.className = `ar-feedback ${isCorrect ? 'ar-correct' : 'ar-incorrect'}`;
          feedback.replaceChildren(el('strong', isCorrect ? 'Riktig!' : 'Ikke helt riktig.'), el('p', isCorrect ? review.explanation : `Riktig svar: ${answer.text} ${review.explanation}`));
          actions.append(button(index + 1 === queue.length ? 'See results' : 'Next question', () => { index++; render(); section.querySelector('h2').focus(); }));
        });
      }
      start(all, false);
    })
    .catch(() => { section.append(el('h2', 'Active Recall'), el('p', 'Could not load the questions. Please reload this page.')); });
})();
