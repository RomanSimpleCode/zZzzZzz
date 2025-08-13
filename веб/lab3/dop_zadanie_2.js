function findMinMaxDigits() {
    const number = document.getElementById('inputNumber').value;
    if (!number) {
        alert("Пожалуйста, введите число.");
        return;
    }

    const digits = number.split('').map(digit => parseInt(digit));
    const minDigit = Math.min(...digits);
    const maxDigit = Math.max(...digits);

    document.getElementById('result').innerHTML = 
        `Наименьшая цифра: ${minDigit}<br>Наибольшая цифра: ${maxDigit}`;
}