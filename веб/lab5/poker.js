const cardImages = {
    'двойка_пики':      'cards/40px-Playing_card_spade_2.svg.png',
    'двойка_черви':     'cards/40px-Playing_card_heart_2.svg.png',
    'двойка_бубны':     'cards/40px-Playing_card_diamond_2.svg.png',
    'двойка_трефы':     'cards/40px-Playing_card_club_2.svg.png',
    'тройка_пики':      'cards/40px-Playing_card_spade_3.svg.png',
    'тройка_черви':     'cards/40px-Playing_card_heart_3.svg.png',
    'тройка_бубны':     'cards/40px-Playing_card_diamond_3.svg.png',
    'тройка_трефы':     'cards/40px-Playing_card_club_3.svg.png',
    'четверка_пики':    'cards/40px-Playing_card_spade_4.svg.png',
    'четверка_черви':   'cards/40px-Playing_card_heart_4.svg.png',
    'четверка_бубны':   'cards/40px-Playing_card_diamond_4.svg.png',
    'четверка_трефы':   'cards/40px-Playing_card_club_4.svg.png',                
    'пятерка_пики':     'cards/40px-Playing_card_spade_5.svg.png',
    'пятерка_черви':    'cards/40px-Playing_card_heart_5.svg.png',
    'пятерка_бубны':    'cards/40px-Playing_card_diamond_5.svg.png',
    'пятерка_трефы':    'cards/40px-Playing_card_club_5.svg.png',
    'шестерка_пики':    'cards/40px-Playing_card_spade_6.svg.png',
    'шестерка_черви':   'cards/40px-Playing_card_heart_6.svg.png',
    'шестерка_бубны':   'cards/40px-Playing_card_diamond_6.svg.png',
    'шестерка_трефы':   'cards/40px-Playing_card_club_6.svg.png',               
    'семерка_пики':     'cards/40px-Playing_card_spade_7.svg.png',
    'семерка_черви':    'cards/40px-Playing_card_heart_7.svg.png',
    'семерка_бубны':    'cards/40px-Playing_card_diamond_7.svg.png',
    'семерка_трефы':    'cards/40px-Playing_card_club_7.svg.png',               
    'восьмерка_пики':   'cards/40px-Playing_card_spade_8.svg.png',
    'восьмерка_черви':  'cards/40px-Playing_card_heart_8.svg.png',
    'восьмерка_бубны':  'cards/40px-Playing_card_diamond_8.svg.png',
    'восьмерка_трефы':  'cards/40px-Playing_card_club_8.svg.png',
    'девятка_пики':     'cards/40px-Playing_card_spade_9.svg.png',
    'девятка_черви':    'cards/40px-Playing_card_heart_9.svg.png',
    'девятка_бубны':    'cards/40px-Playing_card_diamond_9.svg.png',
    'девятка_трефы':    'cards/40px-Playing_card_club_9.svg.png',    
    'десятка_пики':     'cards/40px-Playing_card_spade_10.svg.png',
    'десятка_черви':    'cards/40px-Playing_card_heart_10.svg.png',
    'десятка_бубны':    'cards/40px-Playing_card_diamond_10.svg.png',
    'десятка_трефы':    'cards/40px-Playing_card_club_10.svg.png',
    'валет_пики':       'cards/40px-Playing_card_spade_J.svg.png',
    'валет_черви':      'cards/40px-Playing_card_heart_J.svg.png',
    'валет_бубны':      'cards/40px-Playing_card_diamond_J.svg.png',
    'валет_трефы':      'cards/40px-Playing_card_club_J.svg.png',
    'дама_пики':        'cards/40px-Playing_card_spade_Q.svg.png',
    'дама_черви':       'cards/40px-Playing_card_heart_Q.svg.png',
    'дама_бубны':       'cards/40px-Playing_card_diamond_Q.svg.png',
    'дама_трефы':       'cards/40px-Playing_card_club_Q.svg.png',
    'король_пики':      'cards/40px-Playing_card_spade_K.svg.png',
    'король_черви':     'cards/40px-Playing_card_heart_K.svg.png',
    'король_бубны':     'cards/40px-Playing_card_diamond_K.svg.png',
    'король_трефы':     'cards/40px-Playing_card_club_K.svg.png',                       
    'туз_пики':         'cards/40px-Playing_card_spade_A.svg.png',
    'туз_черви':        'cards/40px-Playing_card_heart_A.svg.png',
    'туз_бубны':        'cards/40px-Playing_card_diamond_A.svg.png',
    'туз_трефы':        'cards/40px-Playing_card_club_A.svg.png'
};

let hand = [];

function addCard() {
    const rank = document.getElementById('rank').value;
    const suit = document.getElementById('suit').value;
    if (hand.length < 5) {
        hand.push({ rank, suit });
    }
    displayHand();
}

function clearHand() {
    hand = [];
    displayHand();
}

function displayHand() {
    const handList = document.getElementById('handList');
    handList.innerHTML = '';

    const maxCardsToShow = 5;

    for (let i = 0; i < hand.length && i < maxCardsToShow; i++) {
        const card = hand[i];
        const cardKey = `${card.rank}_${card.suit}`;
        const imgSrc = cardImages[cardKey];
       // document.getElementById("task2Res").textContent = cardKey;
        const listItem = document.createElement('li');
        const img = document.createElement('img');

        img.src = imgSrc;
        img.alt = `${card.rank} ${card.suit}`;
        img.title = `${card.rank} ${card.suit}`;

        listItem.appendChild(img);
        handList.appendChild(listItem);
    }
}

function determineHandType() {
    var combinations = [];

    if (containsStraightFlush(hand)) {
        console.log("Стрит-флеш");
        combinations.push("Стрит-флеш");
    }

    if (containsFourOfAKind(hand)) {
        console.log("Каре");
        combinations.push("Каре");
    }

    if (containsFullHouse(hand)) {
        console.log("Фулл-хаус");
        combinations.push("Фулл-хаус");
    }

    if (containsFlush(hand)) {
        console.log("Флеш");
        combinations.push("Флеш");
    }

    if (containsStraight(hand)) {
        console.log("Стрит");
        combinations.push("Стрит");
    }

    if (containsThreeOfAKind(hand)) {
        console.log("Тройка");
        combinations.push("Тройка");
    }

    if (containsTwoPairs(hand)) {
        console.log("Две пары");
        combinations.push("Две пары");
    }

    if (containsPair(hand)) {
        console.log("Пара");
        combinations.push("Пара");
    }

    if (combinations.length === 0) {
        console.log("Нет игры");
        combinations.push("Нет игры");
    }

    const result = combinations.join(", ");
    document.getElementById("task2Res").textContent = result;
}

var ranks = ["двойка", "тройка", "четверка", "пятерка", "шестерка",
    "семерка", "восьмерка", "девятка", "десятка", "валет", "дама", "король", "туз"];

function containsNTimes(handRanks, rank, n) {
    var count = 0;
    for (var i = 0; i < handRanks.length; i++)
        if (handRanks[i] == rank) count++;
    return n <= count ? true : false;
}

function containsPair(hand) {
    var result = false;

    for (var i = 0; i < ranks.length; i++) {
        var rank = ranks[i];
        var count = 0;

        for (var j = 0; j < hand.length; j++) {
            if (hand[j].rank === rank) {
                count++;
            }
        }

        if (count >= 2) {
            result = true;
            break;
        }
    }
    
    return result;
}

function containsTwoPairs(hand) {
    var pairRanks = new Set();

    var rankCounts = {};
    for (var i = 0; i < hand.length; i++) {
        var rank = hand[i].rank;
        if (rankCounts[rank] === undefined) {
            rankCounts[rank] = 0;
        }
        rankCounts[rank]++;
    }

    for (var rank in rankCounts) {
        if (rankCounts[rank] >= 2) {
            pairRanks.add(rank);
        }
    }

    return pairRanks.size === 2;
}

function containsThreeOfAKind(hand) {
    for (var i = 0; i < ranks.length; i++) {
        var rank = ranks[i];
        var count = 0;

        for (var j = 0; j < hand.length; j++) {
            if (hand[j].rank === rank) {
                count++;
            }
        }

        if (count >= 3) {
            return true;
        }
    }
    return false;
}

function containsFlush(hand) {
    var suitCounts = {
        "пики": 0,
        "черви": 0,
        "трефы": 0,
        "бубны": 0
    };

    for (var i = 0; i < hand.length; i++) {
        var suit = hand[i].suit;
        suitCounts[suit]++;
    }

    for (var key in suitCounts) {
        if (suitCounts[key] >= 5) {
            return true;
        }
    }

    return false;
}

function containsStraight(hand) {
    const ranksSet = new Set(hand.map(card => card.rank));
    const sortedRanks = [...ranksSet].sort((a, b) => ranks.indexOf(a) - ranks.indexOf(b));
    const consecutiveRanks = ["двойка", "тройка", "четверка", "пятерка", "шестерка", "семерка", "восьмерка", "девятка", "десятка", "валет", "дама", "король", "туз"];
    const consecutiveSlice = consecutiveRanks.slice(consecutiveRanks.indexOf(sortedRanks[0]), consecutiveRanks.indexOf(sortedRanks[0]) + 5);
    return JSON.stringify(consecutiveSlice) === JSON.stringify(sortedRanks);
}

function containsFullHouse(hand) {
    var rankCounts = {};

    for (var i = 0; i < hand.length; i++) {
        var currentRank = hand[i].rank;
        if (rankCounts[currentRank] === undefined) {
            rankCounts[currentRank] = 0;
        }
        rankCounts[currentRank]++;
    }

    var foundTwoOfAKind = false;
    var foundThreeOfAKind = false;

    for (var rank in rankCounts) {
        if (rankCounts[rank] === 2) {
            foundTwoOfAKind = true;
        }
        if (rankCounts[rank] === 3) {
            foundThreeOfAKind = true;
        }
    }

    return foundTwoOfAKind && foundThreeOfAKind;
}

function containsFourOfAKind(hand) {
    var rankCounts = {};

    for (var i = 0; i < hand.length; i++) {
        var currentRank = hand[i].rank;
        if (rankCounts[currentRank] === undefined) {
            rankCounts[currentRank] = 0;
        }
        rankCounts[currentRank]++;
    }

    for (var rank in rankCounts) {
        if (rankCounts[rank] >= 4) {
            return true;
        }
    }

    return false; 
}

function containsStraight(hand) {
    const ranksSet = new Set(hand.map(card => card.rank));
    const sortedRanks = [...ranksSet].sort((a, b) => ranks.indexOf(a) - ranks.indexOf(b));
    const consecutiveRanks = ["двойка", "тройка", "четверка", "пятерка", "шестерка", "семерка", "восьмерка", "девятка", "десятка", "валет", "дама", "король", "туз"];
    const consecutiveSlice = consecutiveRanks.slice(consecutiveRanks.indexOf(sortedRanks[0]), consecutiveRanks.indexOf(sortedRanks[0]) + 5);
    return JSON.stringify(consecutiveSlice) === JSON.stringify(sortedRanks);
}

function containsFlush(hand) {
    var suitCounts = {
        "пики": 0,
        "черви": 0,
        "трефы": 0,
        "бубны": 0
    };

    for (var i = 0; i < hand.length; i++) {
        var suit = hand[i].suit;
        suitCounts[suit]++;
    }

    for (var key in suitCounts) {
        if (suitCounts[key] >= 5) {
            return true;
        }
    }

    return false;
}

function containsStraightFlush(hand) {
    return containsStraight(hand) && containsFlush(hand);
}
