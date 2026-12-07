const ALGORITMOS = {
  bubble: { nome: 'Bubble Sort', cor: '#ef4444' },
  insertion: { nome: 'Insertion Sort', cor: '#f97316' },
  insertionbin: { nome: 'Insertion Sort (busca binária)', cor: '#ec4899' },
  selection: { nome: 'Selection Sort', cor: '#eab308' },
  shell: { nome: 'Shell Sort', cor: '#10b981' },
  heap: { nome: 'Heap Sort', cor: '#06b6d4' },
  quick: { nome: 'Quick Sort', cor: '#3b82f6' },
  quickrand: { nome: 'Quick Sort (pivô aleatório)', cor: '#84cc16' },
  merge: { nome: 'Merge Sort', cor: '#a855f7' }
};

const NOMES_ENTRADA = {
  random: 'Aleatório',
  ascending: 'Crescente',
  descending: 'Decrescente',
  nearly: 'Quase ordenado'
};

let resultados = [];

const form = document.getElementById('experiment-form');
const typeFilter = document.getElementById('type-filter');
const sizeFilter = document.getElementById('size-filter');
const tbody = document.getElementById('results');

let timeChart = null;
let compChart = null;
let movChart = null;
let barChart = null;

if (typeof Chart !== 'undefined') {
  const criarGraficoLinha = (canvasId, labelY) =>
    new Chart(document.getElementById(canvasId), {
      type: 'line',
      data: { labels: [], datasets: [] },
      options: {
        responsive: true,
        maintainAspectRatio: false,
        plugins: { legend: { labels: { color: '#000000' } } },
        scales: {
          x: { ticks: { color: '#949ba8' }, grid: { color: '#2a2f3d' } },
          y: {
            title: { display: true, text: labelY, color: '#949ba8' },
            ticks: { color: '#949ba8' },
            grid: { color: '#2a2f3d' }
          }
        }
      }
    });

  timeChart = criarGraficoLinha('time-chart', 'Tempo (ms)');
  compChart = criarGraficoLinha('comparisons-chart', 'Comparações');
  movChart = criarGraficoLinha('movements-chart', 'Movimentações');

  barChart = new Chart(document.getElementById('bar-chart'), {
    type: 'bar',
    data: { labels: [], datasets: [] },
    options: {
      responsive: true,
      maintainAspectRatio: false,
      plugins: { legend: { display: false } },
      scales: {
        x: { ticks: { color: '#949ba8' }, grid: { color: '#2a2f3d' } },
        y: {
          title: { display: true, text: 'Tempo (ms)', color: '#949ba8' },
          ticks: { color: '#949ba8' },
          grid: { color: '#2a2f3d' }
        }
      }
    }
  });
}

async function medirNoServidorC(algoKey, n, tipo, seed) {
  const params = new URLSearchParams({ algo: algoKey, n, type: tipo, seed });
  const resp = await fetch(`/api/ordenar?${params.toString()}`);
  if (!resp.ok) throw new Error(`HTTP ${resp.status}`);
  return await resp.json();
}

function atualizarGraficos() {
  if (!timeChart) return;

  const tipoSelecionado = typeFilter.value;
  const tamanhoSelecionado = Number(sizeFilter.value);

  const filtradosTipo = resultados.filter((r) => r.tipo === tipoSelecionado);
  const tamanhos = [...new Set(filtradosTipo.map((r) => r.n))].sort((a, b) => a - b);
  const chavesAlgo = [...new Set(filtradosTipo.map((r) => r.algoKey))];

  const montarDatasets = (campo) =>
    chavesAlgo.map((key) => {
      const info = ALGORITMOS[key];
      return {
        label: info.nome,
        borderColor: info.cor,
        backgroundColor: info.cor,
        tension: 0.2,
        data: tamanhos.map((n) => {
          const item = filtradosTipo.find((r) => r.algoKey === key && r.n === n);
          return item && item.status === 'OK' ? item[campo] : null;
        })
      };
    });

  [
    [timeChart, 'tempo'],
    [compChart, 'comparacoes'],
    [movChart, 'movimentacoes']
  ].forEach(([chart, campo]) => {
    chart.data.labels = tamanhos;
    chart.data.datasets = montarDatasets(campo);
    chart.update();
  });

  const filtradosBarra = resultados.filter(
    (r) => r.tipo === tipoSelecionado && r.n === tamanhoSelecionado && r.status === 'OK'
  );

  barChart.data.labels = filtradosBarra.map((r) => ALGORITMOS[r.algoKey].nome);
  barChart.data.datasets = [
    {
      data: filtradosBarra.map((r) => r.tempo),
      backgroundColor: filtradosBarra.map((r) => ALGORITMOS[r.algoKey].cor)
    }
  ];
  barChart.update();
}

function atualizarTabela() {
  tbody.innerHTML = '';
  for (const r of resultados) {
    const tr = document.createElement('tr');
    tr.innerHTML = `
      <td>${ALGORITMOS[r.algoKey].nome}</td>
      <td>${r.n}</td>
      <td>${NOMES_ENTRADA[r.tipo]}</td>
      <td>${r.status === 'OK' ? r.tempo.toFixed(4) : '—'}</td>
      <td>${r.status === 'OK' ? r.comparacoes.toLocaleString('pt-BR') : '—'}</td>
      <td>${r.status === 'OK' ? r.movimentacoes.toLocaleString('pt-BR') : '—'}</td>
      <td>${r.status}</td>
    `;
    tbody.appendChild(tr);
  }
}

typeFilter.addEventListener('change', atualizarGraficos);
sizeFilter.addEventListener('change', atualizarGraficos);

form.addEventListener('submit', async (e) => {
  e.preventDefault();
  const botao = document.getElementById('run');
  botao.disabled = true;
  botao.textContent = 'Executando em C...';

  const inicioGeral = performance.now();

  const algosSelecionados = [...form.querySelectorAll('input[name="algorithm"]:checked')].map(
    (el) => el.value
  );
  const tiposSelecionados = [...form.querySelectorAll('input[name="type"]:checked')].map(
    (el) => el.value
  );

  const tamanhos = document
    .getElementById('sizes')
    .value.split(',')
    .map((s) => Number(s.trim()))
    .filter((n) => n > 0 && n <= 100000);

  const seed = Number(document.getElementById('seed').value);
  resultados = [];

  try {
    for (const tipo of tiposSelecionados) {
      for (const n of tamanhos) {
        for (const algoKey of algosSelecionados) {
          const medicao = await medirNoServidorC(algoKey, n, tipo, seed);
          resultados.push({
            algoKey,
            n,
            tipo,
            ...medicao
          });
        }
      }
    }
  } catch (err) {
    alert('Erro ao comunicar com o servidor C. Verifique se ./servidor está rodando.');
  }

  typeFilter.innerHTML = tiposSelecionados
    .map((t) => `<option value="${t}">${NOMES_ENTRADA[t]}</option>`)
    .join('');

  const tamanhosUnicos = [...new Set(resultados.map((r) => r.n))].sort((a, b) => a - b);
  sizeFilter.innerHTML = tamanhosUnicos
    .map((n) => `<option value="${n}">${n}</option>`)
    .join('');

  const validos = resultados.filter((r) => r.status === 'OK');
  document.getElementById('completed').textContent = validos.length;
  document.getElementById('total-label').textContent = `de ${resultados.length} testes`;

  if (validos.length > 0) {
    const maisRapido = validos.reduce((min, atual) => (atual.tempo < min.tempo ? atual : min));
    document.getElementById('fastest').textContent = `${maisRapido.tempo.toFixed(4)} ms`;
    document.getElementById('fastest-label').textContent = `${ALGORITMOS[maisRapido.algoKey].nome} (n=${maisRapido.n})`;
  }

  const tempoTotal = performance.now() - inicioGeral;
  document.getElementById('elapsed').textContent = `${tempoTotal.toFixed(1)} ms`;

  atualizarTabela();
  atualizarGraficos();

  botao.disabled = false;
  botao.textContent = 'Executar experimento';
});