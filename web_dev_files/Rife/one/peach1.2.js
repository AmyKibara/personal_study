const symbol = document.querySelector(".symbol")

let first = ["cow", "dog", "sheep", "pig"]
for(let i=0; i<1; i++){
    const dayBtn = document.querySelectorAll(".day_btn")[i]
    const check = document.querySelector("check_btn")
    dayBtn.addEventListener("click", function(){
        let symbols = []
        if(dayBtn){
           symbols.push(first)
           console.log(symbols)
        }
       })
}

//we want to have an array of symbols, each unique to its day such that when a day is clicked it pushes only the specific array of the day to the array in studyarea which is then texted out with them symbols at random, all whilst clearing out the previous array. Can also have reminder section for practice where all items are there now randomly generated, separate btn really with full-on array, basically, and reuse a fxn please. 





