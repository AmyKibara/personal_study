let start=document.getElementById("start")
let firstName = "Patrick"
let lastName = "Star"
fullName = firstName + " " + lastName
let greeting = "Hi there,"
function late(){
    start.textContent = greeting + " " + fullName + "!"
}
late()
let amounting = document.getElementById("plus")
let secret = 0
function increase(){
    secret += 3
    amounting.textContent = secret
}
function decrease(){
    secret -= 1
    amounting.textContent = secret
}

let errer = document.getElementById("err")
function error(){
    errer.innerText = "Something went wrong, please try again!"
}

let num1 = 0
let num2 = 0
let first =document.getElementById("num-1")
let second = document.getElementById("num-2")
let bol = document.getElementById("sign")
let ans = document.getElementById("result")
first.textContent = num1
second.textContent = num2
ans.textContent = "..."
bol.textContent = "?"
function onemore(){
    num1 += 1
    first.textContent = num1
}
function twomore(){
    num1 -= 1
    first.textContent = num1
}
function oneless(){
    num2 += 1
    second.textContent = num2
}
function twoless(){
    num2 -= 1
    second.textContent = num2
}
function add(){
    bol.textContent = "+"
    ans.textContent = num1 + num2
}
function subtract(){
    bol.textContent = "-"
    ans.textContent = num1 - num2
}
function divide(){
    bol.textContent = "÷"
    ans.textContent = num1 / num2
}
function multiply(){
    bol.textContent = "×"
    ans.textContent = num1 * num2
}


