(function () {
  var data = [
    { name: "Debt Free", desc: "Pay off your entire debt", cat: "debt" },
    { name: "First Payment", desc: "Make your first debt payment", cat: "debt" },
    { name: "Halfway There", desc: "Reduce your debt below 50,000", cat: "debt" },
    { name: "Almost Free", desc: "Reduce your debt below 1,000", cat: "debt" },
    { name: "Debt Specialist", desc: "Pay 500,000 total debt", cat: "debt" },
    { name: "Bailout", desc: "Survive bankruptcy with House's Mercy", cat: "debt" },
    { name: "First Steps", desc: "Play your first hand", cat: "hands" },
    { name: "Beginner's Luck", desc: "Win your first hand", cat: "hands" },
    { name: "Welcome to the Real Game", desc: "Lose your first hand", cat: "hands" },
    { name: "Not a Total Loss", desc: "Push your first hand", cat: "hands" },
    { name: "Gambler", desc: "Play 10 hands", cat: "hands" },
    { name: "Patience", desc: "Play 100 hands", cat: "hands" },
    { name: "On a Roll", desc: "Win 5 hands in a row", cat: "streaks" },
    { name: "Unstoppable", desc: "Win 10 hands in a row", cat: "streaks" },
    { name: "The House Is Watching", desc: "Win 20 hands in a row", cat: "streaks" },
    { name: "Rough Night", desc: "Lose 5 hands in a row", cat: "streaks" },
    { name: "Rock Bottom", desc: "Lose 10 hands in a row", cat: "streaks" },
    { name: "Double or Nothing", desc: "Win 3 all-ins in a row", cat: "streaks" },
    { name: "Perfectionist", desc: "Win 10 hands in a row without using items", cat: "streaks" },
    { name: "Pocket Change", desc: "Reach 1,000 chips", cat: "chips" },
    { name: "Comfortable", desc: "Reach 10,000 chips", cat: "chips" },
    { name: "High Roller", desc: "Reach 100,000 chips", cat: "chips" },
    { name: "Millionaire", desc: "Reach 1,000,000 chips", cat: "chips" },
    { name: "Whale", desc: "Wager 1,000,000 chips total", cat: "chips" },
    { name: "House Always Wins", desc: "Lose 100,000 chips total", cat: "chips" },
    { name: "All In", desc: "Bet every chip you have", cat: "bets" },
    { name: "YOLO", desc: "Win an all-in bet", cat: "bets" },
    { name: "High Stakes", desc: "Win an all-in at Prestige 3+", cat: "bets" },
    { name: "Close Call", desc: "Win a hand on your last possible chip", cat: "bets" },
    { name: "Comeback Kid", desc: "Win after under 100 chips", cat: "bets" },
    { name: "Twenty-One", desc: "Hit blackjack", cat: "cards" },
    { name: "Twice as Nice", desc: "Hit 10 blackjacks", cat: "cards" },
    { name: "Bust", desc: "Go over 21", cat: "cards" },
    { name: "Snake Eyes", desc: "Lose with exactly 22", cat: "cards" },
    { name: "Clutch", desc: "Win a hand with exactly 21", cat: "cards" },
    { name: "Mercy Killer", desc: "Win with exactly 21 using 5 or more cards", cat: "cards" },
    { name: "Perfect Blackjack", desc: "Blackjack on your first hand of a run", cat: "cards" },
    { name: "Dealer's Bane", desc: "Make the dealer bust 50 times", cat: "cards" },
    { name: "Untouchable", desc: "Win a hand without using items", cat: "items" },
    { name: "Shopper", desc: "Buy something from the Black Market", cat: "items" },
    { name: "Collector", desc: "Own every passive item at once", cat: "items" },
    { name: "Big Spender", desc: "Spend 50,000 chips in the Black Market", cat: "items" },
    { name: "Sold Everything", desc: "Sell every last item you own", cat: "items" },
    { name: "Full House", desc: "Own 3 of every one-time item at once", cat: "items" },
    { name: "Rising Star", desc: "Reach Prestige 3", cat: "prestige" },
    { name: "Ascended", desc: "Reach maximum prestige", cat: "prestige" },
    { name: "Clean Slate", desc: "Complete a prestige", cat: "prestige" },
    { name: "Completionist", desc: "Unlock every other achievement", cat: "prestige" },
    { name: "Super Gambling", desc: "P5, all items, all achievements", cat: "prestige" },
    { name: "Ghost", desc: "Win with dealer hidden", cat: "cards" }
  ];

  var grid = document.getElementById("ach-grid");
  var filter = document.getElementById("ach-filter");
  if (!grid || !filter) return;

  var current = "all";

  function render() {
    grid.innerHTML = "";
    for (var i = 0; i < data.length; i++) {
      if (current !== "all" && data[i].cat !== current) continue;
      var card = document.createElement("div");
      card.className = "ach-card";
      card.innerHTML =
        '<div class="ach-tag">' + data[i].cat + '</div>' +
        '<div class="ach-name">' + data[i].name + '</div>' +
        '<div class="ach-desc">' + data[i].desc + '</div>';
      grid.appendChild(card);
    }
  }

  filter.addEventListener("click", function (e) {
    if (e.target.tagName !== "BUTTON") return;
    var buttons = filter.querySelectorAll("button");
    for (var i = 0; i < buttons.length; i++) buttons[i].classList.remove("active");
    e.target.classList.add("active");
    current = e.target.getAttribute("data-cat");
    render();
  });

  render();
})();