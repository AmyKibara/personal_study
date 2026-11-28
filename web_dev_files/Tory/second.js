let smallImgs = document.querySelectorAll(".click_image");

smallImgs.forEach(function(img) {
    img.addEventListener("click", function() {
        // Find the parent container that holds both the image and the modal
        let parentContainer = this.closest('.image_container'); // Use a new class for a common parent
        
        if (parentContainer) {
            // Find the divclass element within that specific container
            let divclass = parentContainer.querySelector('.divclass');
            
            if (divclass) {
                divclass.style.display = "flex";
            }
        }
    });
});

let closeBtns = document.querySelectorAll(".closebtn");
closeBtns.forEach(function(btn) {
    btn.addEventListener("click", function() {
        let divclass = this.closest('.divclass');
        if (divclass) {
            divclass.style.display = "none";
        }
    });
});

let navBtn = document.querySelector(".nav-btn");
navBtn.style.background = "linear-gradient(#d27a7a, #963939)"; 
navBtn.addEventListener("click", function() {
    let chapterNav = document.querySelector(".chapter_nav");
    if (chapterNav.style.display === "block") {
        navBtn.style.background = "linear-gradient(#d27a7a, #963939)"; 
        chapterNav.style.display = "none";
    } else {
        navBtn.style.background = "linear-gradient( #a54141ff, #140a0aff)";
        chapterNav.style.display = "block";
    }
});