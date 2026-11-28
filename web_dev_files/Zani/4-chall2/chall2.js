// let person = {
//     name:"Kit",
//     age:7,
//     country:"Slovakia"
// }
// function logData(){
//     console.log(person.name + " is " + person.age +" years old and lives in " + person.country)
// }
// logData()

// let age = 66
// if(age < 6){
//     console.log("free")
// }else if(age >= 6, age <= 17){
//     console.log("Child discount")
// }
// else if(age > 17, age < 27){
//     console.log("Student discount")
// }
// else if(age >= 27, age < 66){
//     console.log("Full price matey")
// }else{
//     console.log("Seniorz discount")
// }

// let lager = ["Azandi","Kawara","Rezania","Pasternio","Kipleva"]
// lager.unshift("Hi yall")
// for(let i=0; i < lager.length; i ++){
//     console.log("- " + lager[i])
// }

// let day = 16
// let week = "Monday"
// if(week === "Thr" && day === 16 || day === 10){
//     console.log("🫠ded")
// }else{
//     console.log("🌚")
// }

// let hands = ["rock", "paper", "scissors"]
// function meow(){
// return hands[Math.floor(Math.random() *hands.length)]
// }
// console.log(meow())

let fruit = ["🍎","🍊","🍎","🍎","🍊", "🍇", "🍇"]
let appleshelf = document.querySelector(".apple")
let orangeshelf = document.querySelector(".orange")
let grapeshelf = document.querySelector(".grape")
function arrain(){
    for(let i=0; i < fruit.length; i++){
        if(fruit[i]==="🍎"){
            orangeshelf.textContent += "🍎"
        }else if(fruit[i] === "🍊"){
            appleshelf.textContent += "🍊"
        }else{
            grapeshelf.textContent += "🍇"
        }
    }
}
arrain()