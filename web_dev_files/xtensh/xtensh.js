// function input(){
//   console.log("hi")  
// }

// const box = document.querySelector(".box")
// box.addEventListener("click", function(){
// console.log("not today pal😞")
// })

// const button = document.getElementById("input-btn")
// button.addEventListener("click", function(){
//     console.log("wrong button matey!")
// })

// let leads = []
// const button = document.getElementById("input-btn")
// button.addEventListener("click", function()
// {leads.push("yellooo")
// console.log(leads)  
// })

let leads = [""]
const button = document.getElementById("input-btn")
const inputplace = document.getElementById("inputer")
const list = document.querySelector(".list") 
const deleter = document.getElementById("del-btn")
const taber = document.getElementById("save-btn")
const previous = localStorage.getItem("links")
//console.log(previous)
if(previous){
    leads = JSON.parse(previous)
    render(leads)
}
button.addEventListener("click", function(){
    leads.push(inputplace.value)
    render(leads)
    inputplace.value = ""
    console.log(leads)
    
})

taber.addEventListener("click", function(){
    //console.log(tabs[0].url)
    chrome.tabs.query({active:true, currentWindow:true}, function(tabs){
       leads.push(tabs[0].url)
    render(leads)  
    })
   
})
function render(leaders){
    let listitems = ""
    for(let i = 0; i < leaders.length; i++){
        listitems +=`
        <li>
        <a href="${leaders[i]}" target="_blank">${leaders[i]}</a>
        </li>`
    }
    list.innerHTML = listitems
    localStorage.setItem("links", JSON.stringify(leads))
}
deleter.addEventListener("click", function(){
    deleter.style.backgroundColor = "red"
    localStorage.clear()
    leads = []
    render(leads)
   
})


//localStorage.setItem("soda", "sevenups")
//console.log(localStorage.getItem("soda"))
//localStorage.clear()

// let cars = `["bugartee"]`
// cars = JSON.parse(cars)
// cars.push("meowza")
// console.log(cars)
// cars = JSON.stringify(cars)
// console.log(typeof cars)

//console.log(Boolean([0]))


// let buying = document.querySelector(".purchase")
// buying.innerHTML = "<button onclick='bought()'>BUY</button>"
// function bought(){
//     buying.innerHTML += "<p>Thank you bud</p>"
//     me.textContent = "😌"
// }

// let hello = document.querySelector(".hi")
// function color(){
//     hello.style.border = "10px solid white"
// }

// let me = document.createElement("p")
// me.textContent = "Well?"
// document.getElementById("body").append(me)

// const receiver = "Maelard"
// const sender = "Kitana"
// const email =`
// Hey,

// How's it going ${receiver} ?

// With love, ${sender} ☺️`
// console.log(email)

// const greets = document.getElementById("greets")
// function welcomeUser(greeting, namer, emoji){
//     greets.textContent = 
//     `${greeting}, ${namer} !! ${emoji}`
// }
// welcomeUser("Hola😌", "Conchesa", "💃")

// function sum(no1, no2){
//     console.log(no1 + no2)
// }
// sum(3, 4)
// sum(9 + 2, 100)

// function getFirst(arr){
//     return arr[3]
// }
// let ray = ["cow", "dog", "sheep", "cat"]
// console.log(getFirst(ray))