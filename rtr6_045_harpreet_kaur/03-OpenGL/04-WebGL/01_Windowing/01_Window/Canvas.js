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
}