// let firstCard = 11
// let secondCard = 3
// let sum = firstCard + secondCard
// console.log(sum)
// if (sum < 21){
//     console.log("Do you want to draw another card?🙂")
// }else if(sum === 21){
//     console.log("You've got Blackjack!🥳")
// }else{
//     console.log("You're out!😐")
// }

// let age = 20
// if (age <= 20) {
//     console.log("Go to bed, young one.🛌")
// }else{
//     console.log("Let's Paartttaayyy!!😎")
// }

// let age = 100
// if (age < 100){
//     console.log("Nearly there champ!")
// }else if ( age === 100){
//     console.log("Here is your birthday card from the king!🥳")
// }else{
//     console.log("Don't tell me you lost it...🤦‍♂️")
// }

//console.log(3 < 2) // false
let cards = []
let sum = 0
let hasJack = false
let isAlive = false
let message = ""
let info = document.querySelector("#instruct")
let summ = document.getElementById("sums")
let kads = document.querySelector(".kadi")
let player = {
  naming : "Connor O'Maley",
  chips: 145
}
// console.log(cards)
function getRandomCard(){
  let fries= Math.floor(Math.random() * 13) + 1
  if(fries > 10){
    return 10
  } else if(fries === 1){
    return 11
  }else{
    return fries
  }
}
function start(){
let firstCard = getRandomCard()
let secondCard = getRandomCard()
cards = [firstCard, secondCard]
sum = cards[0] + cards[1]
  isAlive = true
  render()
}
function render(){
  kads.textContent = "Cards: "
  for(let i = 0; i < cards.length; i++){
    kads.textContent += cards [i] + " "
  }
summ.textContent = "Sum: " + sum

if (sum <= 20) {
  message = "Do you want to draw a new card?🙂"
}else if(sum === 21) {
  message = "You've got Blackjack!🥳"
  hasJack = true
}else{
  message = "You're out!😐"
  isAlive = false
}
info.textContent = message 
}

function newcard(){
  if (isAlive === true && hasJack === false){
  let plus = getRandomCard()
  sum += plus
  cards.push(plus)
  render()
  }
  
}
let role = document.querySelector(".rules")
function rules(){
  role.textContent ="Get a sum of 21 to win! Any more and you're out, any less and add more cards to try to win. To reset, just start the game again. Have fun!😎"
}
let end = document.querySelector(".outro")
let salute = ["Good luck, " + player.naming + " 🫠"]
for(let iv = 0; iv < salute.length; iv ++){
  end.textContent += salute[iv]
}

// let pets = ["Kit", "Kitten", "Kenai", "Keeta", "Gumball", "Darwin", "Anais"]
// console.log(pets[0])
// console.log(pets[5])
// console.log(pets[7])
// console.log(pets[-1])
// console.log(pets.length)

// let kitten = ["name is Kitten", 21 + 4, true ]
// let cow = "rabbits!"
// kitten.push(cow)
// console.log(kitten)
// kitten.pop()
// console.log(kitten)

// for (let count = 10; count < 21; count += 1){
//   console.log(count)
// }

// for(let i = 0; i < 6; i += 1){
//   console.log(i)
// } 

// for(let i = 100; i >= 100, i <= 1000; i += 100){
//   console.log(i)
// }

// let cari = [2, 4, 9, 5, 67]
// for(let i = 0; i < cari.length; i++){
//   console.log(cari[i])
// }

// let pets=["kit", "kiteen", "kenai", "keeta", "gumball", "darwin", "anais", "you"]
// for(let i = 0; i < pets.length; i ++ ){
//   console.log(pets[i])
// }

// let player1 = 720
// let player2 = 435
// function totalrace(){
// return player1 + player2
// }
// let total = totalrace()

// let randomMan = Math.random()
// console.log(randomMan)

// let randomMan = Math.random() * 6.1
// console.log(randomMan)

// let random = Math.floor(randomMan)
// console.log(random)

// let randomMan = Math.floor( Math.random() * 6) + 1
// console.log(randomMan)

// function randomDice(){
// return Math.floor(Math.random() * 6) + 1
// } 
// console.log(randomDice())

// let completed = false
// let hintsLeft = false
// if(completed === false && hintsLeft === false){
//   solution()
// }
// function solution(){
// console.log("show answer...")
// }

// let likesMovies = true
// let likeseries = true
// if (likesMovies === false || likeseries === false){
//   recommend()
// }
// function recommend(){
//   console.log("def for you.")
// }

// let castle = {
//   space: 10,
//   location: "Nevada",
//   isSafe: false,
//   persons:["mom", "kid", "runaways"]
// }
// console.log(castle.persons.length)