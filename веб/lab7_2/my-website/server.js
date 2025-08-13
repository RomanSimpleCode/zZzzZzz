const express = require("express");
const app = express();
const port = 3001;

app.use(express.static("public"));

app.get("/", (req, res) => {
    res.sendFile(__dirname + "/client/index.html");
});

app.listen(port, () => {
    console.log(`Server is running on http://localhost:${port}`);
});

const http = require("http");
const bodyParser = require("body-parser");
app.use(bodyParser.urlencoded({ extended: true }));

const toDos = [
    {
        description: "Купить продукты",
        tags: ["шопинг", "рутина"]
    },
    {
        description: "Сделать несколько новых задач",
        tags: ["писательство", "работа"]
    },
    {
        description: "Подготовиться к лекции в понедельник",
        tags: ["работа", "преподавание"]
    },
    {
        description: "Ответить на электронные письма",
        tags: ["работа"]
    },
    {
        description: "Вывести Грейси на прогулку в парк",
        tags: ["рутина", "питомцы"]
    },
    {
        description: "Закончить писать книгу",
        tags: ["писательство", "работа"]
    }
];

app.use(express.static(__dirname + "/client"));

http.createServer(app).listen(3000);

app.get("/todos.json", function (req, res) {
    res.json(toDos);
});

app.post("/todos", function (req, res) {
    console.log("Данные были отправлены на сервер!");
    const newToDo = req.body;
    console.log(newToDo);
    toDos.push(newToDo);
    res.json({ message: "Вы размещаетесь на сервере!" });
});
