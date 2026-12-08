// =========================================================================
//  app.js - the browser side.
//  It does NOT calculate zakat. It only sends the form to the C++ program
//  (POST /api/calculate) and shows the answer it gets back.
// =========================================================================

const form = document.getElementById('zakatForm');
const resultBox = document.getElementById('result');

// Show numbers the Bangladeshi way: 1,50,000.00
const taka = (n) => '৳ ' + Number(n).toLocaleString('en-IN', { minimumFractionDigits: 2, maximumFractionDigits: 2 });

const escapeHtml = (s) => String(s).replace(/[&<>"']/g, (c) =>
  ({ '&': '&amp;', '<': '&lt;', '>': '&gt;', '"': '&quot;', "'": '&#39;' }[c]));

const EMPTY_HTML = resultBox.innerHTML;   // the "your result appears here" card

// Change "gram" / "bhori" labels when the unit changes.
function updateUnitLabels() {
  const name = form.elements.unit.value === 'bhori' ? 'bhori' : 'gram';
  document.querySelectorAll('.unitName').forEach((el) => { el.textContent = name; });
}
form.querySelectorAll('input[name="unit"]').forEach((r) => r.addEventListener('change', updateUnitLabels));

// Simple check before sending: only digits, commas and one dot allowed.
function validate() {
  let ok = true;
  form.querySelectorAll('input[inputmode="decimal"]').forEach((input) => {
    const v = input.value.replace(/,/g, '').trim();
    const bad = v !== '' && !/^\d*\.?\d+$|^\d+\.$/.test(v);
    input.classList.toggle('invalid', bad);
    if (bad) ok = false;
  });
  return ok;
}

form.addEventListener('input', (e) => {
  if (e.target.classList.contains('invalid')) e.target.classList.remove('invalid');
});

form.addEventListener('submit', async (event) => {
  event.preventDefault();
  if (!validate()) {
    showError('Please enter only positive numbers in the highlighted boxes.');
    return;
  }
  resultBox.className = 'result-card';
  resultBox.innerHTML = '<div class="loading">Calculating…</div>';
  scrollToResultOnMobile();

  try {
    const response = await fetch('/api/calculate', {
      method: 'POST',
      headers: { 'Content-Type': 'application/x-www-form-urlencoded' },
      body: new URLSearchParams(new FormData(form)).toString(),
    });
    const data = await response.json();
    if (!data.ok) { showError(data.error); return; }
    showResult(data);
  } catch (err) {
    showError('Cannot reach the C++ program. Make sure ZakatCalculator is running, then refresh this page.');
  }
});

form.addEventListener('reset', () => {
  setTimeout(() => {
    updateUnitLabels();
    form.querySelectorAll('.invalid').forEach((el) => el.classList.remove('invalid'));
    resultBox.className = 'result-card empty';
    resultBox.innerHTML = EMPTY_HTML;
  });
});

// Demo values for the presentation.
document.getElementById('sampleBtn').addEventListener('click', () => {
  const sample = {
    unit: 'bhori', nisab: 'silver', goldPrice: '180000', silverPrice: '3000',
    goldWeight: '2', silverWeight: '5', cash: '25000', bank: '150000',
    business: '80000', investment: '50000', receivable: '20000',
    personal: '3500000', debts: '40000', bills: '10000',
  };
  Object.entries(sample).forEach(([k, v]) => { form.elements[k].value = v; });
  form.elements.hawl.checked = true;
  form.elements.receivableRecoverable.checked = true;
  form.querySelectorAll('.invalid').forEach((el) => el.classList.remove('invalid'));
  updateUnitLabels();
});

function scrollToResultOnMobile() {
  if (window.matchMedia('(max-width: 1000px)').matches) {
    resultBox.scrollIntoView({ behavior: 'smooth', block: 'start' });
  }
}

function showError(message) {
  resultBox.className = 'result-card';
  resultBox.innerHTML = '<p class="error">' + escapeHtml(message) + '</p>';
}

function showResult(d) {
  const percent = d.nisabThreshold > 0 ? (d.netWealth / d.nisabThreshold) * 100 : 0;
  const ringPercent = Math.min(100, percent);

  const rows = d.items.map((it) => {
    let tag;
    if (it.type === 'Liability') tag = '<span class="tag debt">minus</span>';
    else if (it.counted) tag = '<span class="tag yes">counted</span>';
    else tag = '<span class="tag no">exempt</span>';
    return '<tr><td>' + escapeHtml(it.category) +
      (it.details ? '<span class="sub">' + escapeHtml(it.details) + '</span>' : '') +
      '</td><td>' + tag + '</td><td class="num">' + taka(it.amount) + '</td></tr>';
  }).join('');

  const pill = d.eligible ? 'Zakat due' : (d.netWealth >= d.nisabThreshold ? 'Hawl pending' : 'Below nisab');

  resultBox.className = 'result-card';
  resultBox.innerHTML =
    '<div class="result-hero ' + (d.eligible ? '' : 'no') + '">' +
      '<span class="status-pill">' + pill + '</span>' +
      '<div class="label">Zakat payable</div>' +
      '<div class="amount">' + taka(d.zakatPayable) + '</div>' +
      '<p class="msg">' + escapeHtml(d.message) + '</p>' +
    '</div>' +
    '<div class="result-body">' +
      '<div class="nisab-meter">' +
        '<div class="ring" style="--p:' + ringPercent.toFixed(1) + '"><span>' + Math.round(ringPercent) + '%</span></div>' +
        '<div><strong>' + (percent >= 100 ? 'Nisab reached' : 'Nisab not reached') + '</strong>' +
        '<p>Net wealth is ' + Math.round(percent) + '% of the ' + escapeHtml(d.nisabMetal.toLowerCase()) +
        ' nisab (' + d.nisabGrams + ' g = ' + taka(d.nisabThreshold) + ')</p></div>' +
      '</div>' +
      '<table class="summary">' +
        '<tr><td>Zakatable assets</td><td>' + taka(d.totalZakatable) + '</td></tr>' +
        '<tr><td>Less: liabilities</td><td class="minus">− ' + taka(d.totalLiabilities) + '</td></tr>' +
        '<tr class="total"><td>Net zakatable wealth</td><td>' + taka(d.netWealth) + '</td></tr>' +
        '<tr><td>Zakat rate</td><td>' + d.zakatRate + ' %</td></tr>' +
        (d.totalExempt > 0 ? '<tr><td>Exempt (not counted)</td><td>' + taka(d.totalExempt) + '</td></tr>' : '') +
      '</table>' +
      (rows ? '<div class="breakdown-title">Breakdown</div><table class="breakdown">' + rows + '</table>' : '') +
      '<button class="btn btn-outline print-btn" onclick="window.print()">Print / Save as PDF</button>' +
    '</div>';
}

updateUnitLabels();
