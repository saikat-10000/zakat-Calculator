// =========================================================================
//  app.js - the browser side.
//  It does NOT calculate zakat. It only sends the form to the C++ program
//  (POST /api/calculate) and shows the answer it gets back.
// =========================================================================

const form = document.getElementById('zakatForm');
const resultBox = document.getElementById('result');
const unitSelect = document.getElementById('unit');

// Show numbers the Bangladeshi way: 1,50,000.00
const taka = (n) => '৳ ' + Number(n).toLocaleString('en-IN', { minimumFractionDigits: 2, maximumFractionDigits: 2 });

const escapeHtml = (s) => String(s).replace(/[&<>"']/g, (c) =>
  ({ '&': '&amp;', '<': '&lt;', '>': '&gt;', '"': '&quot;', "'": '&#39;' }[c]));

// Change "gram" / "bhori" labels when the unit changes.
function updateUnitLabels() {
  const name = unitSelect.value === 'bhori' ? 'bhori' : 'gram';
  document.querySelectorAll('.unitName').forEach((el) => { el.textContent = name; });
}
unitSelect.addEventListener('change', updateUnitLabels);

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

form.addEventListener('submit', async (event) => {
  event.preventDefault();
  if (!validate()) {
    showError('Please enter only positive numbers in the red boxes.');
    return;
  }
  resultBox.className = 'card result';
  resultBox.innerHTML = '<h2>Result</h2><p class="muted">Calculating…</p>';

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
    resultBox.className = 'card result empty';
    resultBox.innerHTML = '<h2>Result <span class="bn">ফলাফল</span></h2>' +
      '<p class="muted">Fill in the form and press <b>Calculate Zakat</b>.</p>';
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
  updateUnitLabels();
});

function showError(message) {
  resultBox.className = 'card result';
  resultBox.innerHTML = '<h2>Result</h2><p class="error">' + escapeHtml(message) + '</p>';
}

function showResult(d) {
  const percent = d.nisabThreshold > 0 ? Math.min(100, (d.netWealth / d.nisabThreshold) * 100) : 0;

  const rows = d.items.map((it) => {
    let tag;
    if (it.type === 'Liability') tag = '<span class="tag debt">minus</span>';
    else if (it.counted) tag = '<span class="tag yes">counted</span>';
    else tag = '<span class="tag no">exempt</span>';
    return '<tr><td>' + escapeHtml(it.category) +
      (it.details ? '<span class="sub">' + escapeHtml(it.details) + '</span>' : '') +
      '</td><td>' + tag + '</td><td class="num">' + taka(it.amount) + '</td></tr>';
  }).join('');

  resultBox.className = 'card result';
  resultBox.innerHTML =
    '<h2>Result <span class="bn">ফলাফল</span></h2>' +
    '<div class="big ' + (d.eligible ? '' : 'no') + '">' +
      '<div class="label">Zakat payable</div>' +
      '<div class="amount">' + taka(d.zakatPayable) + '</div>' +
      '<p class="msg">' + escapeHtml(d.message) + '</p>' +
    '</div>' +
    '<table class="summary">' +
      '<tr><td>Zakatable assets</td><td>' + taka(d.totalZakatable) + '</td></tr>' +
      '<tr><td>Less: liabilities</td><td>− ' + taka(d.totalLiabilities) + '</td></tr>' +
      '<tr class="total"><td>Net zakatable wealth</td><td>' + taka(d.netWealth) + '</td></tr>' +
      '<tr><td>Nisab (' + escapeHtml(d.nisabMetal) + ', ' + d.nisabGrams + ' g)</td><td>' + taka(d.nisabThreshold) + '</td></tr>' +
      '<tr><td>Zakat rate</td><td>' + d.zakatRate + ' %</td></tr>' +
      (d.totalExempt > 0 ? '<tr><td>Exempt (not counted)</td><td>' + taka(d.totalExempt) + '</td></tr>' : '') +
    '</table>' +
    '<div class="bar"><div style="width:' + percent.toFixed(1) + '%"></div></div>' +
    '<div class="bar-caption">Your net wealth is ' + percent.toFixed(0) + '%' +
      (percent >= 100 ? ' (or more)' : '') + ' of the nisab</div>' +
    (rows ? '<table class="breakdown"><tr><th>Item</th><th></th><th class="num">Amount</th></tr>' + rows + '</table>' : '') +
    '<button class="btn print-btn" onclick="window.print()">Print / Save as PDF</button>';
}

updateUnitLabels();
