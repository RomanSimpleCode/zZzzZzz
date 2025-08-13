function checkDigits() {
    const m = document.getElementById('numberM').value;
    const n = document.getElementById('numberN').value;
    const digitsM = new Set(m);
    const digitsN = new Set(n);
    let hasCommonDigits = false;

    digitsM.forEach(digit => {
        if (digitsN.has(digit)) {
            hasCommonDigits = true;
        }
    });

    const resultText = hasCommonDigits ? "В числах есть совпадающие цифры." : "Совпадающих цифр в числах нет.";
    document.getElementById('result').innerText = resultText;
}