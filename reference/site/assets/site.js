(() => {
  'use strict';
  const $ = (s) => document.querySelector(s);
  const modal = $('#search-modal'), q = $('#search-input'), results = $('#search-results');

  // Every page, in sidebar order: { key, title, group }. The sidebar is the one list of pages.
  const pages = [];
  {
    let group = '';
    document.querySelectorAll('.sidebar .nav-group, .sidebar a.nav-item[data-page]').forEach((el) => {
      if (el.classList.contains('nav-group')) group = el.textContent.trim();
      else pages.push({ key: el.dataset.page, title: el.textContent.trim(), group });
    });
  }

  // ---- Browser-local "mark page complete" progress ----
  let store = null;
  try { store = localStorage; } catch (e) {}
  const key = (p) => 'esp32lab.done.' + p;
  const isDone = (p) => { try { return store?.getItem(key(p)) === 'yes'; } catch (e) { return false; } };

  function syncProgress() {
    document.querySelectorAll('[data-page]').forEach((el) => el.classList.toggle('completed', isDone(el.dataset.page)));
    const button = $('[data-mark-done]');
    if (button) {
      const done = isDone(button.dataset.markDone);
      button.setAttribute('aria-pressed', String(done));
      button.textContent = done ? '✓ Completed locally' : '○ Mark page complete';
    }
    const milestones = pages.filter((p) => /^(mastermind|magnets)\/0[1-9]/.test(p.key));
    const badge = $('#progress-count');
    if (badge) badge.textContent = milestones.filter((p) => isDone(p.key)).length + ' / ' + milestones.length + ' milestones marked in this browser';
  }
  const mark = $('[data-mark-done]');
  mark?.addEventListener('click', () => {
    try { store?.setItem(key(mark.dataset.markDone), isDone(mark.dataset.markDone) ? 'no' : 'yes'); } catch (e) {}
    syncProgress();
  });
  syncProgress();

  // ---- Full-text search: fetches every page the first time search opens ----
  // (needs the pages served over http, e.g. `task reference`; browsers block fetch on file://)
  let index = null;
  function loadIndex() {
    if (index) return index;
    const parser = new DOMParser();
    index = Promise.all(pages.map(async (p) => {
      try {
        const html = await (await fetch(window.LAB_BASE + '/' + p.key + '.html')).text();
        const doc = parser.parseFromString(html, 'text/html');
        const summary = doc.querySelector('.article-summary')?.textContent.trim() || '';
        const text = (doc.querySelector('article.content')?.textContent || '').replace(/\s+/g, ' ');
        return { ...p, summary, text };
      } catch (e) {
        return { ...p, summary: '', text: '' };
      }
    }));
    return index;
  }

  function show() {
    if (!modal) return;
    modal.classList.add('open');
    q.value = '';
    draw('');
    q.focus();
  }
  function hide() { modal?.classList.remove('open'); }
  $('#search-open')?.addEventListener('click', show);
  modal?.addEventListener('click', (e) => { if (e.target === modal) hide(); });
  document.addEventListener('keydown', (e) => {
    if (e.key === 'Escape') hide();
    if ((e.key === '/' && !['INPUT', 'TEXTAREA'].includes(document.activeElement?.tagName)) || ((e.ctrlKey || e.metaKey) && e.key.toLowerCase() === 'k')) {
      e.preventDefault();
      show();
    }
  });

  async function draw(query) {
    if (!results) return;
    let items = await loadIndex();
    if (query !== q.value) return; // a newer keystroke already redrew
    results.replaceChildren();
    if (query.trim()) {
      const terms = query.toLowerCase().split(/\s+/).filter(Boolean);
      items = items
        .map((it) => {
          const name = it.title.toLowerCase(), txt = it.text.toLowerCase();
          return { ...it, score: terms.reduce((s, t) => s + (name.includes(t) ? 8 : txt.includes(t) ? 1 : -40), 0) };
        })
        .filter((it) => it.score >= 0)
        .sort((a, b) => b.score - a.score);
    }
    items = items.slice(0, 15);
    if (!items.length) {
      const p = document.createElement('p');
      p.className = 'search-empty';
      p.textContent = 'No results. Try “encoder”, “0x35”, or “power”.';
      results.append(p);
      return;
    }
    for (const it of items) {
      const d = document.createElement('div');
      d.className = 'search-result';
      d.tabIndex = 0;
      const strong = document.createElement('strong');
      strong.textContent = it.title;
      const small = document.createElement('small');
      small.textContent = it.group + (it.summary ? ' · ' + it.summary : '');
      d.append(strong, small);
      d.addEventListener('click', () => { location.href = window.LAB_BASE + '/' + it.key + '.html'; });
      d.addEventListener('keydown', (e) => { if (e.key === 'Enter') d.click(); });
      results.append(d);
    }
  }
  q?.addEventListener('input', () => draw(q.value));

  // ---- Mobile menu and code-block copy buttons ----
  $('#menu-toggle')?.addEventListener('click', () => $('.sidebar')?.classList.toggle('open'));
  document.querySelectorAll('.copy-code').forEach((btn) => btn.addEventListener('click', async () => {
    const code = btn.closest('.code-wrap')?.querySelector('code')?.textContent || '';
    try {
      await navigator.clipboard.writeText(code);
      btn.textContent = 'Copied';
      setTimeout(() => (btn.textContent = 'Copy'), 1400);
    } catch (e) {
      btn.textContent = 'Select text to copy';
    }
  }));
})();
