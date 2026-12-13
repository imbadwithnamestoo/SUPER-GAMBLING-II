(function () {
  var toggles = document.querySelectorAll(".spoiler-toggle");
  for (var i = 0; i < toggles.length; i++) {
    toggles[i].addEventListener("click", function () {
      this.parentElement.classList.toggle("open");
    });
  }
})();