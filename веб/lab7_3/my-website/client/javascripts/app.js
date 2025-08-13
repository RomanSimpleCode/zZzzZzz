var main = function (parkingData) {
	$(".tabs a span").toArray().forEach(function (element) {
		$(element).on("click", function () {
			var $element = $(element),
				$content;
			$(".tabs a span").removeClass("active");
			$element.addClass("active");
			$("main .content").empty();

			if ($element.parent().is(":nth-child(1)")) {
				$content = $("<div>");
				var sortedData = organizeByDate(parkingData, 'desc');
				sortedData.forEach(function(car) {
					car.plate.forEach(function (plate) {
						var $mClassDiv = $("<div>").addClass("mClass");
						$mClassDiv.append($("<h4>").text("Гос.номер: " + plate));
						$mClassDiv.append($("<h4>").text("Место парковки: " + car.parkingSpace));
						$mClassDiv.append($("<h4>").text("Дата: " + car.date));
						$mClassDiv.append($("<h4>").text("Владелец: " + car.ownerName));
						$content.append($mClassDiv);
					});
				});
			} else if ($element.parent().is(":nth-child(2)")) {
				$content = $("<div>");
				var sortedData = organizeByDate(parkingData, 'asc');
				sortedData.forEach(function(car) {
					car.plate.forEach(function (plate) {
						var $mClassDiv = $("<div>").addClass("mClass");
						$mClassDiv.append($("<h4>").text("Гос.номер: " + plate));
						$mClassDiv.append($("<h4>").text("Место парковки: " + car.parkingSpace));
						$mClassDiv.append($("<h4>").text("Дата: " + car.date));
						$mClassDiv.append($("<h4>").text("Владелец: " + car.ownerName));
						$content.append($mClassDiv);
					});
				});
			} else if ($element.parent().is(":nth-child(3)")) {
				var tags = organizeByPlate(parkingData);
				$content = $("<div>");

				for (var plate in tags) {
					var $plateHeader = $("<h3>").text(plate),
						$plateList = $("<ul>");
					tags[plate].forEach(function (car) {
						var $carItem = $("<li>").text(
							"Место парковки: " + car.parkingSpace + " - " + "Дата: " + car.date + " - " + "Владелец: " + car.ownerName
						);
						$plateList.append($carItem);
					});
					$content.append($plateHeader);
					$content.append($plateList);
				}
			} else if ($element.parent().is(":nth-child(4)")) {
				$content = $("<div>");
				var schedule = organizeByDate(parkingData, 'asc');

				var dates = {};
				schedule.forEach(function(car) {
					if (!dates[car.date]) {
						dates[car.date] = {};
					}
					if (!dates[car.date][car.ownerName]) {
						dates[car.date][car.ownerName] = [];
					}
					dates[car.date][car.ownerName].push(car);
				});

				for (var date in dates) {
					var $dateDiv = $("<div>").addClass("mClass").append($("<h3>").text("Дата: " + date));
					for (var owner in dates[date]) {
						var $ownerDiv = $("<div>").addClass("mList").append($("<h4>").text("Владелец: " + owner));
						dates[date][owner].forEach(function(car) {
							car.plate.forEach(function(plate) {
								var $carDiv = $("<div>").addClass("mList");
								$carDiv.append($("<h4>").text("Гос.номер: " + plate));
								$carDiv.append($("<h4>").text("Место парковки: " + car.parkingSpace));
								$ownerDiv.append($carDiv);
							});
						});
						$dateDiv.append($ownerDiv);
					}
					$content.append($dateDiv);
				}
			} else if ($element.parent().is(":nth-child(5)")) {
				var $plateLabel = $("<p>").text("Гос.номер: "),
					$plateInput = $("<input>").addClass("plate"),
					$spaceLabel = $("<p>").text("Место парковки: "),
					$spaceInput = $("<input>").addClass("parkingSpace"),
					$dateLabel = $("<p>").text("Дата: "),
					$dateInput = $("<input>").addClass("date"),
					$ownerLabel = $("<p>").text("Владелец: "),
					$ownerInput = $("<input>").addClass("ownerName"),
					$button = $("<button>").text("Добавить");

				$content = $("<div>");
				$content.append($plateLabel);
				$content.append($plateInput);
				$content.append($spaceLabel);
				$content.append($spaceInput);
				$content.append($dateLabel);
				$content.append($dateInput);
				$content.append($ownerLabel);
				$content.append($ownerInput);
				$content.append($button);

				$button.on("click", function () {
					var plateString = $plateInput.val();
					var plates = plateString.split(",").map(function (plate) {
						return plate.trim();
					});
					var space = $spaceInput.val();
					var date = $dateInput.val();
					var owner = $ownerInput.val();

					parkingData.push({
						"plate": plates,
						"parkingSpace": space,
						"date": date,
						"ownerName": owner
					});

					$plateInput.val("");
					$spaceInput.val("");
					$dateInput.val("");
					$ownerInput.val("");
				});
			}
			$("main .content").append($content);
			return false;
		});
	});
	$(".tabs a:first-child span").trigger("click");
};

function organizeByDate(parkingData, order) {
	return parkingData.sort(function(a, b) {
		if (order === 'asc') {
			return new Date(a.date) - new Date(b.date);
		} else {
			return new Date(b.date) - new Date(a.date);
		}
	});
}

function organizeByPlate(parkingData) {
	var plates = {};
	parkingData.forEach(function (car) {
		car.plate.forEach(function (plate) {
			if (!plates[plate]) {
				plates[plate] = [];
			}
			plates[plate].push(car);
		});
	});
	return plates;
}

$(document).ready(function () {
	var parkingData = [
		{
			"plate": ["ABC123", "DEF456"],
			"parkingSpace": "A1",
			"date": "2024-05-30",
			"ownerName": "John Doe"
		},
		{
			"plate": ["XYZ789", "SFS234"],
			"parkingSpace": "B2",
			"date": "2024-05-29",
			"ownerName": "Jane Smith"
		}
	];
	main(parkingData);
});