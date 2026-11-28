// let count = 5 - 9
// console.log(count)

// let myAge = 35 * 8
// console.log(myAge)
// let myAge = 5
// let humanDog = 7
// humanDog = myAge + 1
// humanDog = myAge
// let myDogAge = myAge * humanDog
// console.log(myDogAge)

// let bonusPoints = 50
// console.log(bonusPoints)
// bonusPoints = bonusPoints * 2
// console.log(bonusPoints)
// bonusPoints = bonusPoints / 4
// console.log(bonusPoints)
// bonusPoints= bonusPoints + 45
// console.log(bonusPoints)

// function meow (){
//     console.log(5)
//     console.log(4)
//     console.log(3)
//     console.log(2)
//     console.log(1)
// }
// // meow()

// function satin(){
//     console.log(42)
// }
// satin()

// let lap1 = 34
// let lap2 = 33
// let lap3 = 36
// function total(){
//    console.log(lap1 + lap2 + lap3)
// }
// total()

// let laps = 0
// function increase(){
//    console.log(laps = laps + 1)
// }

// let comps = 1
// function guide(){
//     console.log(comps = comps + 1)
// }
// guide()
// guide()
// guide()

// let coin = 0 
// function increase(){
//     coin = coin + 1
//     console.log(coin)
// }

let laps = document.getElementById("lap")
let count = 0
function increase(){
    count += 1
    laps.innerText = count
}
function decrease(){
    count -= 1
    laps.innerText = count
}
function save(){
    console.log(count)
}

// let username ="Jace"
// let message="you have three new notifications"
// let noter = username + ", " + message + "!"
// console.log(noter)

// let namer = "Skate"
// let greeting = "Hi, I am "
// let salute = greeting + namer + "😎"
// console.log(salute)

// let points = "4"
// let bonus = "10"
// let total= points + bonus
// console.log(total)
// console.log(100 + "100")

let sup = document.getElementById("hello")
let name="Wendy"
let greeting = "How are you today "
sup.innerText = greeting + name + "?"
sup.innerText +="😎"

let entry = document.getElementById("cloud")
let today = document.getElementById("cloudy")
function save(){
    today.innerText = count
    entry.textContent += count + " | "
    count = 0
    laps.textContent = count
}
