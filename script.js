// script.js
let queue = [];

// Add Order
function addOrder() {
  const id = document.getElementById("orderID").value;
  const name = document.getElementById("customerName").value;
  const item = document.getElementById("foodItem").value;

  if (id === "" || name === "" || item === "") {
    alert("Please fill all fields before adding an order!");
    return;
  }

  const order = { id, name, item };
  queue.push(order);
  alert(`Order ${id} added successfully!`);

  clearInputs();
  displayQueue();
}

// Process Order
function processOrder() {
  if (queue.length === 0) {
    alert("No orders to process!");
    return;
  }

  const order = queue.shift();
  alert(`Processing Order ${order.id}: ${order.name} - ${order.item}`);
  displayQueue();
}

// Display Queue
function displayQueue() {
  const list = document.getElementById("orderList");
  list.innerHTML = "";

  if (queue.length === 0) {
    list.innerHTML = "<li>No orders in queue.</li>";
    return;
  }

  queue.forEach(order => {
    const li = document.createElement("li");
    li.textContent = `Order ${order.id}: ${order.name} - ${order.item}`;
    list.appendChild(li);
  });
}

// Helper: Clear Input Fields
function clearInputs() {
  document.getElementById("orderID").value = "";
  document.getElementById("customerName").value = "";
  document.getElementById("foodItem").value = "";
}
