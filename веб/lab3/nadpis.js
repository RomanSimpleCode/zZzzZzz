const board = document.getElementById('board');

for (let i = 0; i < 8; i++) {
    for (let j = 0; j < 8; j++) {
        const cell = document.createElement('div');
        cell.className = 'cell ' + ((i + j) % 2 === 0 ? 'light' : 'dark');

        // Расставляем шашки: белые слева (в первых трёх рядах на тёмных клетках), чёрные справа (в последних трёх рядах на тёмных клетках)
        if (j < 3 && (i + j) % 2 !== 0) {
            const checker = document.createElement('div');
            checker.className = 'white';
            cell.appendChild(checker);
        } else if (j > 4 && (i + j) % 2 !== 0) {
            const checker = document.createElement('div');
            checker.className = 'black';
            cell.appendChild(checker);
        }

        board.appendChild(cell);
    }
}