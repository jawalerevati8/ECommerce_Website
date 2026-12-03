const API_URL = "https://ecommerce-backend-wie7.onrender.com"

// Load Products from C++ Backend
async function showProducts() {
    const box = document.getElementById("products");

    try {
        const response = await fetch(`${API_URL}/products`);

        if (!response.ok) {
            throw new Error("Unable to load products");
        }

        const products = await response.json();

        box.innerHTML = "";

        products.forEach(product => {
            const card = document.createElement("div");
            card.className = "card";

            const name = document.createElement("h3");
            name.textContent = product.name;

            const price = document.createElement("p");
            price.textContent = `Rs. ${product.price}`;

            const button = document.createElement("button");
            button.textContent = "Add to Cart";
            button.addEventListener("click", () => addToCart(product.id));

            card.append(name, price, button);
            box.appendChild(card);
        });

    } catch (error) {
        box.textContent = "Unable to connect to backend. Please start the server.";
        console.error(error);
    }
}


// Add Product to Cart
async function addToCart(id) {
    try {
        const response = await fetch(`${API_URL}/cart`, {
            method: "POST",
            headers: {
                "Content-Type": "application/json"
            },
            body: JSON.stringify({
                id: id,
                quantity: 1
            })
        });

        const result = await response.json();

        if (!response.ok) {
            throw new Error(result.error || "Unable to add product");
        }

        alert(result.message);
        document.getElementById("bill").innerHTML = "";
        showCart();

    } catch (error) {
        alert(error.message);
        console.error(error);
    }
}


// Display Shopping Cart
async function showCart() {
    const box = document.getElementById("cart");

    try {
        const response = await fetch(`${API_URL}/cart`);

        if (!response.ok) {
            throw new Error("Unable to load cart");
        }

        const data = await response.json();

        box.innerHTML = "";

        if (data.items.length === 0) {
            box.textContent = "Your cart is empty.";
            return;
        }

        data.items.forEach(item => {
            const row = document.createElement("div");
            row.className = "cart-item";

            const details = document.createElement("span");
            details.textContent =
                `${item.name} x ${item.quantity} - Rs. ${item.total}`;

            const button = document.createElement("button");
            button.className = "remove-btn";
            button.textContent = "Remove";
            button.addEventListener("click", () => removeFromCart(item.id));

            row.append(details, button);
            box.appendChild(row);
        });

        const total = document.createElement("h3");
        total.textContent = `Total: Rs. ${data.subtotal}`;
        box.appendChild(total);

    } catch (error) {
        box.textContent = "Unable to load cart.";
        console.error(error);
    }
}


// Remove Product from Cart
async function removeFromCart(id) {
    try {
        const response = await fetch(`${API_URL}/cart/${id}`, {
            method: "DELETE"
        });

        const result = await response.json();

        if (!response.ok) {
            throw new Error(result.error || "Unable to remove product");
        }

        alert(result.message);
        showCart();

    } catch (error) {
        alert(error.message);
        console.error(error);
    }
}


// Checkout
async function checkout() {
    try {
        const response = await fetch(`${API_URL}/checkout`, {
            method: "POST"
        });

        const result = await response.json();

        if (!response.ok) {
            throw new Error(result.error || "Checkout failed");
        }

        document.getElementById("bill").innerHTML = `
            <h3>Order Bill</h3>
            <p>Subtotal: Rs. ${result.subtotal.toFixed(2)}</p>
            <p>GST (18%): Rs. ${result.gst.toFixed(2)}</p>
            <h3>Grand Total: Rs. ${result.grandTotal.toFixed(2)}</h3>
            <p>${result.message}</p>
        `;

        showCart();

    } catch (error) {
        alert(error.message);
        console.error(error);
    }
}


// Load Data when Page Opens
document.addEventListener("DOMContentLoaded", () => {
    showProducts();
    showCart();
});