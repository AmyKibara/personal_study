let head = document.getElementById("h1")
let inputplace = document.getElementById("inputer")
function jiklo(){
    if(inputplace.value === "hello"){
     head.textContent = "wassup"
    }else{
        head.textContent = "red"
    }
}