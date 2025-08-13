document.addEventListener('DOMContentLoaded', () => {
    const canvas = document.getElementById('graph-canvas');
    const ctx = canvas.getContext('2d');

    const zoomInButton = document.getElementById('zoom-in');
    const zoomOutButton = document.getElementById('zoom-out');
    const shiftLeftButton = document.getElementById('shift-left');
    const shiftRightButton = document.getElementById('shift-right');
    const shiftUpButton = document.getElementById('shift-up');
    const shiftDownButton = document.getElementById('shift-down');

    let scaleX = 20; // scale factor for x-axis
    let scaleY = 20; // scale factor for y-axis
    let offsetX = 0; // offset for shifting graph horizontally
    let offsetY = 0; // offset for shifting graph vertically
    const minScale = 5; // minimum scale factor to prevent disappearing
    const maxScale = 100; // maximum scale factor to prevent excessive zoom

    zoomInButton.addEventListener('click', () => {
        if (scaleX * 1.5 <= maxScale && scaleY * 1.5 <= maxScale) {
            scaleX *= 1.5;
            scaleY *= 1.5;
            drawGraph(scaleX, scaleY, offsetX, offsetY);
        }
    });

    zoomOutButton.addEventListener('click', () => {
        if (scaleX / 1.5 >= minScale && scaleY / 1.5 >= minScale) {
            scaleX /= 1.5;
            scaleY /= 1.5;
            drawGraph(scaleX, scaleY, offsetX, offsetY);
        }
    });

    shiftLeftButton.addEventListener('click', () => {
        offsetX += Math.round(scaleX); // move left
        drawGraph(scaleX, scaleY, offsetX, offsetY);
    });

    shiftRightButton.addEventListener('click', () => {
        offsetX -= Math.round(scaleX); // move right
        drawGraph(scaleX, scaleY, offsetX, offsetY);
    });

    shiftUpButton.addEventListener('click', () => {
        offsetY += Math.round(scaleY); // move up
        drawGraph(scaleX, scaleY, offsetX, offsetY);
    });

    shiftDownButton.addEventListener('click', () => {
        offsetY -= Math.round(scaleY); // move down
        drawGraph(scaleX, scaleY, offsetX, offsetY);
    });

    function drawGraph(scaleX, scaleY, offsetX, offsetY) {
        ctx.clearRect(0, 0, canvas.width, canvas.height);
        drawGrid(scaleX, scaleY, offsetX, offsetY);

        ctx.beginPath();
        ctx.moveTo(0, canvas.height / 2);

        const func = x => x - 2 * Math.exp(x);
        const canvasOffsetX = canvas.width / 2;
        const canvasOffsetY = canvas.height / 2;

        for (let x = -canvas.width / 2; x <= canvas.width / 2; x++) {
            const scaledX = (x - offsetX) / scaleX;
            let y = func(scaledX);
            if (!isFinite(y)) continue;
            const canvasX = x + canvasOffsetX;
            const canvasY = -y * scaleY + canvasOffsetY + offsetY;

            ctx.lineTo(canvasX, canvasY);
        }

        ctx.strokeStyle = 'blue';
        ctx.stroke();
    }

    function drawGrid(scaleX, scaleY, offsetX, offsetY) {
        const numLines = 6;
        const stepX = canvas.width / numLines;
        const stepY = canvas.height / numLines;

        ctx.strokeStyle = '#ccc';
        ctx.lineWidth = 0.5;
        ctx.setLineDash([5, 5]);

        // Draw vertical lines
        for (let i = -numLines; i <= numLines; i++) {
            const x = canvas.width / 2 + i * stepX + offsetX % stepX;
            ctx.beginPath();
            ctx.moveTo(x, 0);
            ctx.lineTo(x, canvas.height);
            ctx.stroke();
        }

        // Draw horizontal lines
        for (let i = -numLines; i <= numLines; i++) {
            const y = canvas.height / 2 + i * stepY + offsetY % stepY;
            ctx.beginPath();
            ctx.moveTo(0, y);
            ctx.lineTo(canvas.width, y);
            ctx.stroke();
        }

        ctx.setLineDash([]);

        // Draw axes
        ctx.strokeStyle = 'black';
        ctx.lineWidth = 1;

        // x-axis
        ctx.beginPath();
        ctx.moveTo(0, canvas.height / 2 + offsetY);
        ctx.lineTo(canvas.width, canvas.height / 2 + offsetY);
        ctx.stroke();

        // y-axis
        ctx.beginPath();
        ctx.moveTo(canvas.width / 2 + offsetX, 0);
        ctx.lineTo(canvas.width / 2 + offsetX, canvas.height);
        ctx.stroke();

        // Draw arrow for x-axis
        ctx.beginPath();
        ctx.moveTo(canvas.width - 10, canvas.height / 2 + offsetY - 5);
        ctx.lineTo(canvas.width, canvas.height / 2 + offsetY);
        ctx.lineTo(canvas.width - 10, canvas.height / 2 + offsetY + 5);
        ctx.stroke();

        // Draw arrow for y-axis
        ctx.beginPath();
        ctx.moveTo(canvas.width / 2 + offsetX - 5, 10);
        ctx.lineTo(canvas.width / 2 + offsetX, 0);
        ctx.lineTo(canvas.width / 2 + offsetX + 5, 10);
        ctx.stroke();

        // Draw labels
        ctx.font = '12px Arial';
        ctx.fillStyle = 'black';
        ctx.fillText('x', canvas.width - 15, canvas.height / 2 + offsetY - 10);
        ctx.fillText('y', canvas.width / 2 + offsetX + 10, 15);

        // Draw grid numbers
        const gridStepX = Math.round(stepX / scaleX);
        const gridStepY = Math.round(stepY / scaleY);

        for (let i = -numLines; i <= numLines; i++) {
            if (i !== 0) {
                ctx.fillText(i * gridStepX, canvas.width / 2 + offsetX + i * stepX - 10, canvas.height / 2 + offsetY + 15);
                ctx.fillText(-i * gridStepY, canvas.width / 2 + offsetX - 20, canvas.height / 2 + offsetY + i * stepY + 5);
            }
        }
    }

    // Initial draw
    drawGraph(scaleX, scaleY, offsetX, offsetY);
});
