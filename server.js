const express = require('express');
const cors = require('cors');
const app = express();

app.use(cors());
app.use(express.json());

const copyMat = (m) => JSON.parse(JSON.stringify(m));
const EPS = 1e-9;
const clean = (n) => Math.abs(n) < EPS ? 0 : parseFloat(n.toFixed(4));

function normalizeMatrix(matrix, rows, cols, name) {
    if (!Array.isArray(matrix) || matrix.length !== rows) {
        throw new Error(`${name} harus berukuran ${rows}x${cols}`);
    }
    return matrix.map((row) => {
        if (!Array.isArray(row) || row.length < cols) {
            throw new Error(`${name} harus berukuran ${rows}x${cols}`);
        }
        return row.slice(0, cols).map((v) => {
            const num = Number(v);
            return Number.isFinite(num) ? num : 0;
        });
    });
}

function findPivotRow(m, col, startRow) {
    let pivotRow = startRow;
    let maxVal = Math.abs(m[startRow][col]);
    for (let r = startRow + 1; r < m.length; r++) {
        const v = Math.abs(m[r][col]);
        if (v > maxVal) {
            maxVal = v;
            pivotRow = r;
        }
    }
    return { pivotRow, pivotVal: m[pivotRow][col] };
}

function swapRows(m, i, j) {
    const tmp = m[i];
    m[i] = m[j];
    m[j] = tmp;
}

function getDet(m) {
    if (m.length === 1) return m[0][0];
    if (m.length === 2) return m[0][0] * m[1][1] - m[0][1] * m[1][0];
    return m[0].reduce((acc, val, i) => 
        acc + Math.pow(-1, i) * val * getDet(m.slice(1).map(r => r.filter((_, j) => j !== i))), 0
    );
}

app.post('/calculate', (req, res) => {
    const { operation, matrixA, matrixB, rowsA, colsA, rowsB, colsB } = req.body;
    let result = null;
    let steps = [];
    let split = null;

    const inferredRowsA = Array.isArray(matrixA) ? matrixA.length : 0;
    const inferredColsA = Array.isArray(matrixA) && matrixA[0] ? matrixA[0].length : 0;
    const inferredRowsB = Array.isArray(matrixB) ? matrixB.length : 0;
    const inferredColsB = Array.isArray(matrixB) && matrixB[0] ? matrixB[0].length : 0;

    let aRows = Number(rowsA) || inferredRowsA;
    let aCols = Number(colsA);
    if (!aCols) {
        if (operation === 'GAUSS') aCols = inferredColsA - 1;
        else if (inferredColsB && inferredColsA === inferredColsB + 1) aCols = inferredColsA - 1;
        else aCols = inferredColsA;
    }
    let bRows = Number(rowsB) || inferredRowsB;
    let bCols = Number(colsB) || inferredColsB;

    try {
        if (aRows <= 0 || aCols <= 0) {
            throw new Error("Ukuran Matriks A tidak valid");
        }
        if ((operation === 'PENJUMLAHAN' || operation === 'PENGURANGAN' || operation === 'PERKALIAN') && (bRows <= 0 || bCols <= 0)) {
            throw new Error("Ukuran Matriks B tidak valid");
        }

        const matA = normalizeMatrix(matrixA, aRows, aCols, "Matriks A");

        if (operation === 'PENJUMLAHAN') {
            const matB = normalizeMatrix(matrixB, bRows, bCols, "Matriks B");
            if (aRows !== bRows || aCols !== bCols) {
                throw new Error("Penjumlahan butuh ordo A = ordo B");
            }
            result = matA.map((r, i) => r.map((v, j) => v + matB[i][j]));
            steps.push({ msg: `Operasi A + B (${aRows}x${aCols})`, mat: result });
        } 
        else if (operation === 'PENGURANGAN') {
            const matB = normalizeMatrix(matrixB, bRows, bCols, "Matriks B");
            if (aRows !== bRows || aCols !== bCols) {
                throw new Error("Pengurangan butuh ordo A = ordo B");
            }
            result = matA.map((r, i) => r.map((v, j) => v - matB[i][j]));
            steps.push({ msg: `Operasi A - B (${aRows}x${aCols})`, mat: result });
        } 
        else if (operation === 'PERKALIAN') {
            const matB = normalizeMatrix(matrixB, bRows, bCols, "Matriks B");
            if (aCols !== bRows) {
                throw new Error("Perkalian butuh Kolom A = Baris B");
            }
            result = matA.map(r => 
                Array.from({ length: bCols }, (_, j) => r.reduce((acc, val, k) => acc + val * matB[k][j], 0))
            );
            steps.push({ msg: `Hasil Perkalian Matriks (${aRows}x${bCols})`, mat: result });
        } 
        else if (operation === 'DETERMINAN') {
            if (aRows !== aCols) {
                throw new Error("Determinan hanya untuk matriks persegi");
            }
            result = getDet(matA);
            steps.push({ msg: `Menghitung Determinan Matriks A (${aRows}x${aCols})`, mat: matA });
        }
        else if (operation === 'ADJOIN') {
            if (aRows !== aCols) {
                throw new Error("Adjoin hanya untuk matriks persegi");
            }
            let adj = Array.from({ length: aRows }, () => Array(aCols).fill(0));
            for (let i = 0; i < aRows; i++) {
                for (let j = 0; j < aCols; j++) {
                    let sub = matA.filter((_, r) => r !== i).map(row => row.filter((_, c) => c !== j));
                    adj[j][i] = Math.pow(-1, i + j) * getDet(sub);
                }
            }
            steps.push({ msg: "Matriks Adjoin (Transpose Kofaktor)", mat: adj });
            result = adj;
        }
        else if (operation === 'INVERS_OBE') {
            if (aRows !== aCols) {
                throw new Error("Invers hanya untuk matriks persegi");
            }
            let n = aRows;
            let m = matA.map((row, i) => [...row, ...(Array(n).fill(0).map((_, j) => i === j ? 1 : 0))]);
            steps.push({ msg: "Augmented Matrix [A | I]", mat: copyMat(m), split: n });
            for (let i = 0; i < n; i++) {
                const { pivotRow, pivotVal } = findPivotRow(m, i, i);
                if (Math.abs(pivotVal) < EPS) {
                    throw new Error("Matriks Singular - tidak dapat diinvers");
                }
                if (pivotRow !== i) {
                    swapRows(m, i, pivotRow);
                    steps.push({ msg: `Tukar B${i+1} <-> B${pivotRow+1}`, mat: copyMat(m), split: n });
                }
                let pivot = m[i][i];
                if (Math.abs(pivot - 1) > EPS) {
                    for (let j = 0; j < 2*n; j++) m[i][j] /= pivot;
                    steps.push({ msg: `B${i+1} / ${clean(pivot)}`, mat: copyMat(m), split: n });
                }
                for (let k = 0; k < n; k++) {
                    if (k !== i) {
                        let f = m[k][i];
                        if (Math.abs(f) > EPS) {
                            for (let j = 0; j < 2*n; j++) m[k][j] -= f * m[i][j];
                            steps.push({ msg: `B${k+1} - (${clean(f)} * B${i+1})`, mat: copyMat(m), split: n });
                        }
                    }
                }
            }
            result = m.map(row => row.slice(n));
        }
        else if (operation === 'GAUSS') {
            if (aRows !== aCols) {
                throw new Error("SPL Gauss-Jordan butuh matriks A persegi");
            }
            const matAug = normalizeMatrix(matrixA, aRows, aCols + 1, "Matriks A (Augmented)");
            let n = aRows;
            let m = copyMat(matAug);
            steps.push({ msg: "Matriks SPL Augmented [A | Konstanta]", mat: copyMat(m), split: aCols });
            for (let i = 0; i < n; i++) {
                const { pivotRow, pivotVal } = findPivotRow(m, i, i);
                if (Math.abs(pivotVal) < EPS) {
                    throw new Error("Sistem tidak memiliki solusi unik");
                }
                if (pivotRow !== i) {
                    swapRows(m, i, pivotRow);
                    steps.push({ msg: `Tukar B${i+1} <-> B${pivotRow+1}`, mat: copyMat(m), split: aCols });
                }
                let pivot = m[i][i];
                if (Math.abs(pivot - 1) > EPS) {
                    for (let j = 0; j < aCols + 1; j++) m[i][j] /= pivot;
                    steps.push({ msg: `B${i+1} / ${clean(pivot)}`, mat: copyMat(m), split: aCols });
                }
                for (let k = 0; k < n; k++) {
                    if (k !== i) {
                        let f = m[k][i];
                        if (Math.abs(f) > EPS) {
                            for (let j = 0; j < aCols + 1; j++) m[k][j] -= f * m[i][j];
                            steps.push({ msg: `B${k+1} - (${clean(f)} * B${i+1})`, mat: copyMat(m), split: aCols });
                        }
                    }
                }
            }
            result = m;
            split = aCols;
        }
        else {
            throw new Error("Operasi tidak dikenali");
        }
        res.json({ success: true, data: result, steps: steps, split });
    } catch (err) {
        res.status(400).json({ success: false, message: err.message || "Matriks Singular atau Error" });
    }
});

const PORT = Number(process.env.PORT) || 3001;
app.listen(PORT, () => console.log(`Server running on http://localhost:${PORT}`));