let divclass = document.getElementById("myModal")

function openModal() {
  divclass.style.display = "block";
}

function closeModal(event) {
  // Check if the click was on the modal background, not the image itself
  if (event && event.target.id === "myModal") {
    divclass.style.display = "none";
  } else if (!event) { // For the close button
    divclass.style.display = "none";
  }
}

// Add an event listener to the modal to close it when the background is clicked
divclass.addEventListener("click", closeModal);

// const divclass = document.getElementById("mydivclass");
// const thumbnail = document.querySelector(".clickable-image");
// const closeBtn = document.querySelector(".close");

// thumbnail.onclick = function() {
//   divclass.style.display = "block";
// }

// closeBtn.onclick = function() {
//   divclass.style.display = "none";
// }

// window.onclick = function(event) {
//   if (event.target == divclass) {
//     divclass.style.display = "none";
//   }
// }