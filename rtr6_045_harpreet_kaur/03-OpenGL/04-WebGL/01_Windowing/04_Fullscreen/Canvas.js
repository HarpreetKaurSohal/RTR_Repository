var canvas = null;
var context = null;
var bFullscreen = false;

function main() {
    //get canvas
    canvas = document.getElementById("AMC");

    //error checking
    if (canvas == null) {
        console.log("Canvas element cannot be obtained. \n");
    } else {
        console.log("Canvas element successfully obtained. \n");
    }

    //get 2D context from canvas
    context = canvas.getContext("2d");
    if (context == null) {
        console.log("Context cannot be obtained. \n");
    } else {
        console.log("Context successfully obtained. \n");
    }

    //tell the context to make canvas color black
    context.fillStyle = "black"; //we can use "#000000" as well
    context.fillRect(0, 0, canvas.width, canvas.height);

    drawText("Hello World!!!");

    //register our callback functions as event listeners
    window.addEventListener("keydown", keydown, false);
    window.addEventListener("mousedown", mousedown, false);
}

function keydown(event) {
    //code
    switch (event.keyCode) {
        case 70:
        case 102:
            if (bFullscreen == false) {
                toggleFullscreen();
                drawText("Hello World!!!");
                bFullscreen = true;
            } else {
                toggleFullscreen();
                drawText("Hello World!!!");
                bFullscreen = false;
            }
            break;
    }
}
function mousedown() {
    //code
    //alert("Mouse is clicked.");
}

function toggleFullscreen() {
    //code
    var fullscreen_element =
        document.fullscreenElement || //google chrome
        document.mozFullScreenElement || //mozilla
        document.webkitFullscreenElement || //mac safari
        document.msFullscreenElement || //microsoft edge
        null;

    if (fullscreen_element == null) {
        if (canvas.requestFullscreen) { //if google chrome is used we will get request fullscreen true
            canvas.requestFullscreen();
        } else if (canvas.mozRequestFullScreen) { //if mozilla is used we will get request fullscreen true
            canvas.mozRequestFullScreen();
        } else if (canvas.webkitRequestFullscreen) { //if safari is used we will get request fullscreen true
            canvas.webkitRequestFullscreen();
        } else if (canvas.msRequestFullscreen) { //if ms edge is used we will get request fullscreen true
            canvas.msRequestFullscreen();
        }
    } else {
        if (document.exitFullscreen) { //for chrome and opera
            document.exitFullscreen();
        } else if (document.mozExitFullScreen) { //for mozilla
            document.mozExitFullScreen();
        } else if (document.webkitExitFullscreen) { //for safari
            document.webkitExitFullscreen();
        } else if (document.msExitFullscreen) { //for ms edge
            document.msExitFullscreen();
        }
    }
}

function drawText(text) {
    //code
    //to show the text centrally set context attributes accordingly
    context.textAlign = "center";
    context.textBaseLine = "middle";
    //set the text font
    context.font = "48px sans-serif";
    //set color of the text
    context.fillStyle = "#00ff00";
    //set the text
    context.fillText(text, canvas.width / 2, canvas.height / 2);
}