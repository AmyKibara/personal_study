//DECLARINGS
let code = document.getElementById("unitcode")
let title = document.getElementById("title")
let tNumber = document.getElementById("no_tests")
let tScore = document.getElementById("test_score")
let check1 = document.getElementById("checker1")
let check2 = document.getElementById("checker2")
let check3 = document.getElementById("checker3")
let check4 = document.getElementById("checker4")
let averager = document.getElementById("averager")

//GETTING CODE AND TITLE
check1.addEventListener("click", function(){
    let codeResponse = code.value 
    console.log(codeResponse)
})
check2.addEventListener("click", function(){
    let titleResponse = title.value 
    console.log(titleResponse)
})

// INPUT TEST NUMBER AND TEST SCORE
let scores = []
check4.addEventListener("click", function(){
    if(scores.length < tNumber.value){
        scores.push(parseInt(tScore.value))
        console.log(scores)
    }else{
    console.log("full")
    }
})

//FINDING AVERAGE
function sum(x){
    let sum = 0
    for(let i=0; i<x.length; i++){
        sum += x[i]
    }
    return sum
}

//OUTPUT PLACE
averager.addEventListener("click", function(){
    let result = sum(scores) / parseInt(tNumber.value)
    let grade = ""
    let remarks =""
    if(result >= 70 && result <= 100){
        grade = "A"
        remarks = "neato"
    }else{
        grade = "F"
        remarks = "oh well😢"
    }
    console.log(`
        Unit code: ${code.value}
        Unit title: ${title.value }
        Result: ${result}; 
        Grade: ${grade};
        Remarks: ${remarks}`)
})






