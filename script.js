const gridA = document.getElementById('gridA');
const gridB = document.getElementById('gridB');
const rowsAInput = document.getElementById('rowsA');
const colsAInput = document.getElementById('colsA');
const rowsBInput = document.getElementById('rowsB');
const colsBInput = document.getElementById('colsB');

function clampSize(v) {
    if (!Number.isFinite(v)) return 1;
    return Math.max(v, 1);
}

function getDims() {
    const rowsA = clampSize(parseInt(rowsAInput.value, 10));
    const colsA = clampSize(parseInt(colsAInput.value, 10));
    const rowsB = clampSize(parseInt(rowsBInput.value, 10));
    const colsB = clampSize(parseInt(colsBInput.value, 10));
    rowsAInput.value = rowsA;
    colsAInput.value = colsA;
    rowsBInput.value = rowsB;
    colsBInput.value = colsB;
    return { rowsA, colsA, rowsB, colsB };
}

function buildGrids() {
    const { rowsA, colsA, rowsB, colsB } = getDims();
    gridA.innerHTML = '';
    gridB.innerHTML = '';
    gridA.style.gridTemplateColumns = `repeat(${colsA + 1}, 1fr)`;
    gridB.style.gridTemplateColumns = `repeat(${colsB}, 1fr)`;

    for (let i = 0; i < rowsA; i++) {
        for (let j = 0; j < colsA + 1; j++) {
            const cls = j === colsA ? 'const-col' : '';
            const ph = j === colsA ? 'Res' : `x${j + 1}`;
            gridA.innerHTML += `<input type="number" step="any" class="A-val ${cls}" placeholder="${ph}" value="0">`;
        }
    }
    for (let i = 0; i < rowsB * colsB; i++) {
        gridB.innerHTML += `<input type="number" step="any" class="B-val" value="0">`;
    }
}

function setup() {
    [rowsAInput, colsAInput, rowsBInput, colsBInput].forEach((el) => {
        el.addEventListener('input', buildGrids);
    });
    buildGrids();
}
setup();

function formatN(v) {
    let val = Math.abs(v) < 1e-10 ? 0 : v;
    return Number.isInteger(val) ? val.toString().padStart(8, ' ') : parseFloat(val.toFixed(2)).toString().padStart(8, ' ');
}

function render(data, splitIndex = null) {
    let h = "<pre>";
    data.forEach(row => {
        h += "| ";
        row.forEach((v, i) => {
            h += formatN(v) + " ";
            if (splitIndex !== null && i === splitIndex - 1) h += "| ";
        });
        h += "|\n";
    });
    return h + "</pre>";
}

async function hitung(op) {
    const { rowsA, colsA, rowsB, colsB } = getDims();
    const getA = () => {
        const v = Array.from(document.getElementsByClassName('A-val')).map(i => parseFloat(i.value || 0));
        const rowLen = colsA + 1;
        return Array.from({ length: rowsA }, (_, r) => v.slice(r * rowLen, (r + 1) * rowLen));
    };
    const getB = () => {
        const v = Array.from(document.getElementsByClassName('B-val')).map(i => parseFloat(i.value || 0));
        return Array.from({ length: rowsB }, (_, r) => v.slice(r * colsB, (r + 1) * colsB));
    };

    try {
        const res = await fetch('http://localhost:3000/calculate', {
            method: 'POST',
            headers: {'Content-Type': 'application/json'},
            body: JSON.stringify({ 
                operation: op, 
                matrixA: getA(), 
                matrixB: getB(),
                rowsA,
                colsA,
                rowsB,
                colsB
            })
        });
        
        if (!res.ok) {
            const errorData = await res.json();
            return alert(errorData.message || 'Terjadi kesalahan pada server');
        }
        
        const r = await res.json();
        if(!r.success) return alert(r.message);

        document.getElementById('hasil').innerHTML = typeof r.data === 'number' 
            ? `<h2>${formatN(r.data)}</h2>` 
            : render(r.data, r.split ?? null);

        let sHtml = "";
        r.steps.forEach((s, i) => {
            sHtml += `<div class="step-box"><b>Langkah ${i+1}: ${s.msg}</b><br>${render(s.mat, s.split ?? null)}</div>`;
        });
        document.getElementById('steps').innerHTML = sHtml;
    } catch(e) { 
        console.error('Error:', e);
        alert("Server belum jalan! Pastikan server sudah running di http://localhost:3000"); 
    }
}
