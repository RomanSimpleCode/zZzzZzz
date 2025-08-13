function requestAndCheckFullName() {
    var fullName = prompt('Введите свои фамилию, имя и отчество:');
    
    if(fullName === null) {
        alert('Ввод отменен');
        return;
    }

    var isCorrect = confirm('Вы ввели: ' + fullName + '. Верно?');

    if (isCorrect) {
        alert('Приветствуем, ' + fullName + '!');
    } else {
        alert('Ошибка ввода. Пожалуйста, перезапустите процедуру и введите данные заново.');
    }
}

function performOperation() {
    var x = parseFloat(document.getElementById('number1').value);
    var y = parseFloat(document.getElementById('number2').value);
    var operation = document.getElementById('operation').value;
    var result;

    switch(operation) {
        case '+':
            result = x + y;
            break;
        case '-':
            result = x - y;
            break;
        case '*':
            result = x * y;
            break;
        case '/':
            if(y === 0) {
                alert('Ошибка: Деление на ноль!');
                return;
            } else {
                result = x / y;
            }
            break;
        default:
            alert('Ошибка: Неверный знак операции!');
            return;
    }

    alert('Результат: ' + result);
}