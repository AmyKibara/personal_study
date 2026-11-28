// const player = "Per"
// const opponent = "Nick"
// const game = "AmazingFighter"
// let points = 0
// let hasWon = false
// const body = document.querySelector("body")
// points += 100
// hasWon = true    
// if (hasWon){
//     console.log(`${player} got ${points} points and won the ${game} game! 💃`)
// }else{
//     console.log(`The winner is ${opponent} ! ${player} should embrace dark mode`)
// }

//let gifts = ["cow", "dog", "parrot", "cake"]
// let diseases = ["meow"]
// function gifting(arr){
//     for(let i=0; i<arr.length; i++){ 
//         console.log(arr[i])
//     } 
// }
// gifting(diseases)
// //gifting(gifts)
// //localStorage.setItem("gifts", JSON.stringify(gifts))
// console.log(localStorage.getItem("gifts"))


// let clickcount = 0
// let clicked = document.querySelector(".tryme")
//  clicked.addEventListener("click", function(){
//     clickcount++;
//     if(clickcount === 1){
//         clicked.textContent = "Click me again😉😉"
//         clicked.style.backgroundColor = "rgb(255, 154, 118)"
//         //console.log("you're fun😌")
//     }   
//     if(clickcount === 2){
//     clicked.textContent = "I vanished lol"
//     clicked.style.backgroundColor = "transparent"
//     clicked.style.color = "rgb(255, 154, 118)"
//     //console.log("aww now you're just awfully cute.")
//     }
//})

// let desc1 = "Largest creaters"
// let arr1 = ["Salt", "Pepper", "Sauce", "Rice"]
// function sentence(desc, arr){
//     let base = `The ${arr.length} of ${desc} include `
//     let last = arr.length - 1
//     for(let i = 0; i < arr.length; i++){
//         if (i === last){
//             base += arr[i] + "!"
//         }else{
//             base += arr[i] + ", "
//         }
//     }
//     return base  
// }
// let value = sentence(desc1, arr1)
// console.log(value)
const images = document.querySelector(".images")
let imgs = ["tayak.png", "eloise.png", "presto.png"]
function f(x){
    let imgeses = ""
    for(let i = 0; i<x.length; i++){
        imgeses += `<img src="${x[i]}" alt="peeps">`
    }
    images.innerHTML = imgeses
}
f(imgs)