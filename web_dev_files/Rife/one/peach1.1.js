// let symbols = ["色", "数", "一", "ニ", "三", "四", "五", "六", "七", "八", "九", "十"]
// let meanings = ["count", "color", "one", "two", "three", "four", "five", "six", "seven", "eight", "nine", "ten"]
// let readings = ["kazu", "iro", "ichi", "ni", "san", "yon", "go", "roku", "shichi", "hachi", "kyuu", "juu"]

// const dayBtn = document.querySelector(".day_btn")
// dayBtn.addEventListener("click", function(){
//     dayBtn.style.backgroundColor = "peachpuff"
    
// })
// const checkBtn = document.querySelector(".check_btn")
// //const reading = document.querySelector(".reading")
// const meaning = document.querySelector(".meaning")

// for (let i=0; i<symbols.length; i++){
//     checkBtn.addEventListener("click", function(){
//     checkBtn.style.backgroundColor = "peachpuff"
//     if(meaning.value === meanings[i]){
//         meaning.style.backgroundColor = "limegreen"
//     } else{
//         meaning.style.backgroundColor = "firebrick"
//     }
// })
// }

let triad = ["omega", "sanskript", "thomasin"]
const trial = document.getElementById("trial")
const chuk = document.getElementById("chuk")
let alot = ""
// trial.addEventListener("click", function(){
//     trial.style.backgroundColor = "orange"
// })

chuk.addEventListener("click", function(){
    alot = trial.value
    if (alot === triad[0]){
        chuk.style.backgroundColor = "blue"
    }
})





