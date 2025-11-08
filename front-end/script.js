const display = document.getElementById("display");
const video = document.getElementById("specialVideo");
const calculator = document.getElementById("calculatorContainer");
let lyricsActive = false;

// Append button value
function appendValue(value) {
    if (!lyricsActive) {
        display.value += value;
    }
}

// Clear display
function clearDisplay() {
    if (!lyricsActive) {
        display.value = "";
    }
}

// Delete last character
function deleteLastChar() {
    if (!lyricsActive) {
        display.value = display.value.slice(0, -1);
    }
}

// Calculate expression
function calculate() {
    if (lyricsActive) return;

    if (display.value === "1+1-2") {
        // Trigger video
        lyricsActive = true;
        display.value = "";
        calculator.style.display = "none";   // hide calculator
        video.style.display = "block";       // show video
        video.currentTime = 0;
        video.play();

        // When video ends -> back to calculator
        if (!video._listenerAdded) {
            video.addEventListener("ended", function () {
                video.style.display = "none";    // hide video
                calculator.style.display = "block"; // show calculator again
                display.value = "";
                lyricsActive = false;
            });
            video._listenerAdded = true;
        }
    } else {
        try {
            display.value = eval(display.value.replace(/÷/g, "/").replace(/×/g, "*"));
        } catch {
            display.value = "Error";
        }
    }
}