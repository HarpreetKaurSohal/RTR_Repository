function keydown(event) {
    //code
    alert("Key is pressed.");
}
function mousedown() {
    //code
    alert("Mouse is clicked.");
}

function main() {
    //get canvas
    var canvas = document.getElementById("AMC");

    //error checking
    if (canvas == null) {
        console.log("Canvas element cannot be obtained. \n");
    } else {
        console.log("Canvas element successfully obtained. \n");
    }

    //get 2D context from canvas
    var context = canvas.getContext("2d");
    if (context == null) {
        console.log("Context cannot be obtained. \n");
    } else {
        console.log("Context successfully obtained. \n");
    }

    //tell the context to make canvas color black
    context.fillStyle = "black"; //we can use "#000000" as well
    context.fillRect(0, 0, canvas.width, canvas.height);

    //to show the text centrally set context attributes accordingly
    context.textAlign = "center";
    context.textBaseLine = "middle";
    //set the text font
    context.font = "48px sans-serif";
    //set color of the text
    context.fillStyle = "#00ff00";
    //set the text
    var str = "Hello World!!!";
    context.fillText(str, canvas.width / 2, canvas.height / 2);

    //register our callback functions as event listeners
    window.addEventListener("keydown", keydown, false);
    window.addEventListener("mousedown", mousedown, false);
}