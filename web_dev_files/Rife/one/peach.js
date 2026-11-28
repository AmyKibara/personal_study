const kenji = document.querySelectorAll(".kenji")
for(let i = 0; i < kenji.length; i++ ){
    let meaning = document.querySelectorAll(".mean")[i]
    let mean = document.querySelectorAll(".means")[i]
    let sound = document.querySelectorAll(".sound")[i]
    let sounds = document.querySelectorAll(".sounds")[i]
    const button = document.querySelectorAll(".button")[i]
button.addEventListener("click", function(){
    if(meaning.value === mean.innerHTML){
        meaning.style.backgroundColor = "limegreen"
   }else{
       meaning.style.backgroundColor = "red"
   }
   if(sound.value === sounds.innerHTML){
        sound.style.backgroundColor = "limegreen"
     }else{
    sound.style.backgroundColor = "red"
    }
})
}


// const prize = document.querySelector(".prize")
// prize.addEventListener("click", function(){
//     if(meaning.style.backgroundColor === "limegreen"){
//         prize.textContent = "ola"
//     }
// })