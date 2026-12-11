// FoodPoint - Frontend and Backend API Integration
// Step 14.1: Shared API connection
// Step 14.2: Dashboard dynamic data
// Step 14.3: Menu Management integration

(function () {
    "use strict";

    const API_BASE_URL = "http://127.0.0.1:8081";

    // Shows a clear message whenever the C++ backend cannot be reached.
    function showBackendUnavailable() {
        if (!document.body) return;

        let alertBox = document.getElementById("backend-connection-alert");
        if (alertBox) return;

        alertBox = document.createElement("div");
        alertBox.id = "backend-connection-alert";
        alertBox.setAttribute("role", "alert");
        alertBox.setAttribute("aria-live", "assertive");
        alertBox.style.cssText = [
            "position:fixed",
            "top:12px",
            "left:50%",
            "transform:translateX(-50%)",
            "width:calc(100% - 32px)",
            "max-width:620px",
            "box-sizing:border-box",
            "z-index:99999",
            "display:flex",
            "align-items:center",
            "justify-content:space-between",
            "gap:12px",
            "padding:14px 16px",
            "border:1px solid #f0b4b4",
            "border-radius:10px",
            "background:#fff1f1",
            "color:#8b1e1e",
            "box-shadow:0 4px 18px rgba(0,0,0,.14)",
            "font:600 14px/1.45 Arial,sans-serif"
        ].join(";");

        const message = document.createElement("span");
        message.textContent = "Backend server is unavailable. Please start FoodPointServer.exe on port 8081.";

        const retryButton = document.createElement("button");
        retryButton.type = "button";
        retryButton.textContent = "Retry";
        retryButton.style.cssText = "flex:0 0 auto;border:0;border-radius:6px;padding:8px 12px;background:#8b1e1e;color:#fff;font-weight:600;cursor:pointer;";
        retryButton.addEventListener("click", async function () {
            retryButton.disabled = true;
            retryButton.textContent = "Checking...";
            try {
                await checkConnection();
                window.location.reload();
            } catch (error) {
                retryButton.disabled = false;
                retryButton.textContent = "Retry";
            }
        });

        alertBox.append(message, retryButton);
        document.body.appendChild(alertBox);
    }

    function hideBackendUnavailable() {
        const alertBox = document.getElementById("backend-connection-alert");
        if (alertBox) alertBox.remove();
    }

    async function apiRequest(endpoint, options = {}) {
        const requestOptions = {
            method: options.method || "GET",
            headers: { "Accept": "application/json", ...options.headers }
        };

        if (options.body !== undefined) {
            requestOptions.headers["Content-Type"] = "application/json";
            requestOptions.body = typeof options.body === "string"
                ? options.body : JSON.stringify(options.body);
        }

        let response;
        try {
            response = await fetch(API_BASE_URL + endpoint, requestOptions);
        } catch (error) {
            showBackendUnavailable();
            throw new Error("Cannot connect to FoodPoint C++ server. Make sure FoodPointServer.exe is running on port 8081.");
        }

        let data;
        try {
            data = await response.json();
        } catch (error) {
            throw new Error("Backend returned an invalid JSON response.");
        }

        if (!response.ok || data.success === false) {
            throw new Error(data.message || "API request failed. HTTP status: " + response.status);
        }
        return data;
    }

    async function checkConnection() {
        try {
            const result = await apiRequest("/api/health");
            hideBackendUnavailable();
            console.log("FoodPoint backend connected:", result.message);
            return result;
        } catch (error) {
            showBackendUnavailable();
            throw error;
        }
    }

    function formatAmount(amount) {
        return Number(amount || 0).toLocaleString("en-PK", {
            maximumFractionDigits: 2,
            minimumFractionDigits: 0
        });
    }

    function createCell(text) {
        const cell = document.createElement("td");
        cell.textContent = text;
        return cell;
    }

    // STEP 14.2 - DASHBOARD
    function renderRecentOrders(orders) {
        const tableBody = document.getElementById("dashboard-recent-orders");
        if (!tableBody) return;
        tableBody.replaceChildren();

        if (!orders || orders.length === 0) {
            const row = document.createElement("tr");
            const cell = createCell("No orders available yet.");
            cell.colSpan = 4;
            row.appendChild(cell);
            tableBody.appendChild(row);
            return;
        }

        orders.forEach(function (order) {
            const row = document.createElement("tr");
            row.appendChild(createCell("#" + order.orderId));
            row.appendChild(createCell(order.customerName || "N/A"));
            row.appendChild(createCell("Rs. " + formatAmount(order.subtotal)));

            const statusCell = document.createElement("td");
            const badge = document.createElement("span");
            badge.classList.add("status");
            const status = order.status || "Pending";
            badge.classList.add(status.toLowerCase());
            badge.textContent = status;
            statusCell.appendChild(badge);
            row.appendChild(statusCell);
            tableBody.appendChild(row);
        });
    }

    function renderDashboard(data) {
        const fields = {
            "dashboard-total-food-items": data.totalFoodItems,
            "dashboard-total-orders": data.totalOrders,
            "dashboard-pending-orders": data.pendingOrders,
            "dashboard-completed-orders": data.completedOrders,
            "dashboard-order-summary": "Preparing: " + data.preparingOrders,
            "dashboard-preparing-summary": "Preparing: " + data.preparingOrders
        };

        Object.keys(fields).forEach(function (id) {
            const element = document.getElementById(id);
            if (element) element.textContent = fields[id];
        });
        renderRecentOrders(data.recentOrders);
    }

    async function loadDashboard() {
        if (!document.getElementById("dashboard")) return;
        try {
            const data = await apiRequest("/api/dashboard");
            renderDashboard(data);
            console.log("FoodPoint dashboard data loaded successfully.");
        } catch (error) {
            console.error("Dashboard loading failed:", error.message);
            const body = document.getElementById("dashboard-recent-orders");
            if (body) {
                body.replaceChildren();
                const row = document.createElement("tr");
                const cell = createCell("Unable to load dashboard data. Check the backend server.");
                cell.colSpan = 4;
                row.appendChild(cell);
                body.appendChild(row);
            }
        }
    }

    // STEP 14.3 - MENU MANAGEMENT
    let menuItems = [];
    let editingFoodId = null;

    function renderMenu(items) {
        const grid = document.getElementById("food-grid");
        if (!grid) return;
        grid.replaceChildren();

        if (!items || items.length === 0) {
            const message = document.createElement("p");
            message.textContent = "No food items found.";
            grid.appendChild(message);
            return;
        }

        items.forEach(function (food) {
            const card = document.createElement("div");
            card.className = "food-card";
            card.dataset.category = food.categoryKey || "";

            const imageArea = document.createElement("div");
            imageArea.className = "food-image";
            if (food.image) {
                const image = document.createElement("img");
                image.src = food.image;
                image.alt = food.foodName || "Food item";
                image.loading = "lazy";
                image.onerror = function () { image.style.display = "none"; };
                imageArea.appendChild(image);
            }

            const category = document.createElement("span");
            category.className = "food-category";
            category.textContent = food.category || "Other";
            imageArea.appendChild(category);

            const details = document.createElement("div");
            details.className = "food-details";

            const name = document.createElement("h3");
            name.textContent = food.foodName || "Unnamed food";

            const description = document.createElement("p");
            description.textContent = food.description || "";

            const bottom = document.createElement("div");
            bottom.className = "food-bottom";

            const price = document.createElement("div");
            price.className = "food-price";
            const currency = document.createElement("span");
            currency.textContent = "Rs. ";
            price.appendChild(currency);
            price.appendChild(document.createTextNode(formatAmount(food.price)));

            const actions = document.createElement("div");
            actions.className = "food-actions";

            const edit = document.createElement("button");
            edit.type = "button";
            edit.className = "edit-btn";
            edit.textContent = "✏";
            edit.setAttribute("aria-label", "Edit " + food.foodName);
            edit.addEventListener("click", function () { openFoodModal(food); });

            const remove = document.createElement("button");
            remove.type = "button";
            remove.className = "delete-btn";
            remove.textContent = "🗑";
            remove.setAttribute("aria-label", "Delete " + food.foodName);
            remove.addEventListener("click", function () { deleteFood(food.foodId); });

            actions.append(edit, remove);
            bottom.append(price, actions);
            details.append(name, description, bottom);
            card.append(imageArea, details);
            grid.appendChild(card);
        });

        applyMenuFilters();
    }

    async function loadMenu() {
        if (!document.getElementById("food-grid")) return;
        try {
            const result = await apiRequest("/api/menu");
            menuItems = result.menu || [];
            renderMenu(menuItems);
            console.log("FoodPoint menu loaded:", menuItems.length, "items.");
        } catch (error) {
            console.error("Menu loading failed:", error.message);
            const grid = document.getElementById("food-grid");
            if (grid) {
                grid.replaceChildren();
                const message = document.createElement("p");
                message.textContent = "Unable to load menu. Check the backend server.";
                grid.appendChild(message);
            }
        }
    }

    function applyMenuFilters() {
        const grid = document.getElementById("food-grid");
        if (!grid) return;
        const search = document.getElementById("menu-search");
        const term = search ? search.value.trim().toLowerCase() : "";
        const active = document.querySelector(".category-btn.active");
        const selected = active ? active.dataset.category || "all" : "all";

        grid.querySelectorAll(".food-card").forEach(function (card) {
            const name = card.querySelector("h3")?.textContent.toLowerCase() || "";
            const description = card.querySelector(".food-details p")?.textContent.toLowerCase() || "";
            const matchesSearch = name.includes(term) || description.includes(term);
            const matchesCategory = selected === "all" || card.dataset.category === selected;
            card.hidden = !(matchesSearch && matchesCategory);
        });
    }

    function openFoodModal(food) {
        const modal = document.getElementById("foodModal");
        const form = document.getElementById("foodForm");
        if (!modal || !form) return;

        form.reset();
        editingFoodId = food ? Number(food.foodId) : null;
        const title = document.getElementById("food-modal-title");

        if (food) {
            title.textContent = "Edit Food";
            document.getElementById("foodName").value = food.foodName || "";
            const categoryLabels = {
                burger: "Burgers",
                pizza: "Pizza",
                snacks: "Snacks",
                drinks: "Drinks"
            };
            document.getElementById("foodCategory").value =
                categoryLabels[food.categoryKey] || food.category || "";
            document.getElementById("foodPrice").value = food.price;
            document.getElementById("foodDescription").value = food.description || "";
            document.getElementById("foodImage").value = food.image || "";
        } else {
            title.textContent = "Add New Food";
        }
        modal.hidden = false;
    }

    function closeFoodModal() {
        const modal = document.getElementById("foodModal");
        if (modal) modal.hidden = true;
        editingFoodId = null;
    }

    async function saveFood(event) {
        event.preventDefault();
        // Send raw menu text; C++ trims and validates it before saving.
        const foodName = document.getElementById("foodName").value;
        const category = document.getElementById("foodCategory").value;
        const price = Number(document.getElementById("foodPrice").value);
        const description = document.getElementById("foodDescription").value;
        const image = document.getElementById("foodImage").value;

        // Food name, category and price validation is authoritative in the C++ backend.
        // Keep this function focused on collecting form data and sending the API request.

        const wasEditing = editingFoodId !== null;

        const foodData = {
            foodName: foodName,
            category: category,
            price: price,
            description: description,
            image: image
        };

        // Existing ID is sent only when updating an existing menu item.
        // New Food IDs are generated by the C++ backend.
        if (wasEditing) {
            foodData.foodId = editingFoodId;
        }

        const button = document.querySelector("#foodForm .save-btn");
        if (button) button.disabled = true;

        try {
            if (wasEditing) {
                await apiRequest("/api/menu/" + editingFoodId, {
                    method: "PUT",
                    body: foodData
                });
            } else {
                await apiRequest("/api/menu", {
                    method: "POST",
                    body: foodData
                });
            }
            closeFoodModal();
            await loadMenu();
            alert(wasEditing ? "Food item updated successfully." : "Food item added successfully.");
        } catch (error) {
            alert(error.message);
            console.error("Saving food failed:", error.message);
        } finally {
            if (button) button.disabled = false;
        }
    }

    async function deleteFood(foodId) {
        const food = menuItems.find(function (item) {
            return Number(item.foodId) === Number(foodId);
        });
        if (!food || !confirm('Delete "' + food.foodName + '" from the menu?')) return;

        try {
            await apiRequest("/api/menu/" + foodId, { method: "DELETE" });
            await loadMenu();
            alert("Food item deleted successfully.");
        } catch (error) {
            alert(error.message);
            console.error("Deleting food failed:", error.message);
        }
    }

    function setupMenuEvents() {
        if (!document.getElementById("food-grid")) return;

        document.getElementById("add-food-button")?.addEventListener("click", function () {
            openFoodModal(null);
        });
        document.getElementById("foodForm")?.addEventListener("submit", saveFood);
        document.getElementById("menu-search")?.addEventListener("input", applyMenuFilters);

        document.querySelectorAll(".category-btn").forEach(function (button) {
            button.addEventListener("click", function () {
                document.querySelectorAll(".category-btn").forEach(function (item) {
                    item.classList.remove("active");
                });
                button.classList.add("active");
                applyMenuFilters();
            });
        });

        document.querySelectorAll(".close-modal, .cancel-btn").forEach(function (button) {
            button.addEventListener("click", closeFoodModal);
        });

        document.getElementById("foodModal")?.addEventListener("click", function (event) {
            if (event.target === this) closeFoodModal();
        });

        loadMenu();
    }

    // ==========================================
    // STEP 14.4 - NEW ORDER FRONTEND INTEGRATION
    // ==========================================

    let orderMenuItems = [];
    let orderPreviewRequestId = 0;

    // Load actual food items from C++ backend
    async function loadOrderMenu() {

        const grid = document.getElementById("order-food-grid");

        if (!grid) return;

        try {

            const result = await apiRequest("/api/menu");

            orderMenuItems = result.menu || [];

            renderOrderMenu(orderMenuItems);

            console.log(
                "New Order menu loaded:",
                orderMenuItems.length,
                "items."
            );

        } catch (error) {

            console.error("Order menu loading failed:", error.message);

            grid.replaceChildren();

            const message = document.createElement("p");

            message.textContent =
                "Unable to load menu. Check backend server.";

            grid.appendChild(message);
        }
    }


    // Display food items dynamically
    function renderOrderMenu(items) {

        const grid = document.getElementById("order-food-grid");

        if (!grid) return;

        grid.replaceChildren();

        if (!items || items.length === 0) {

            const message = document.createElement("p");

            message.textContent = "No food items available.";

            grid.appendChild(message);

            return;
        }

        items.forEach(function (food) {

            const card = document.createElement("div");

            card.className = "order-food-card";

            card.dataset.category = food.categoryKey || "";


            // Food image
            if (food.image) {

                const image = document.createElement("img");

                image.src = food.image;

                image.alt = food.foodName || "Food item";

                image.loading = "lazy";

                image.onerror = function () {
                    image.style.display = "none";
                };

                card.appendChild(image);
            }


            // Food details
            const details = document.createElement("div");

            details.className = "order-food-details";


            const name = document.createElement("h3");

            name.textContent = food.foodName || "Unnamed Food";


            const price = document.createElement("p");

            price.textContent =
                "Rs. " + formatAmount(food.price);


            const label = document.createElement("label");

            label.textContent = "Quantity";


            const quantity = document.createElement("input");

            quantity.type = "number";

            quantity.className = "order-quantity";

            quantity.min = "0";

            quantity.max = "99";

            quantity.step = "1";

            quantity.value = "0";

            quantity.dataset.foodId = food.foodId;

            quantity.setAttribute(
                "aria-label",
                "Quantity for " + food.foodName
            );


            details.append(
                name,
                price,
                label,
                quantity
            );

            card.appendChild(details);

            grid.appendChild(card);

        });

        applyOrderCategoryFilter();
    }


    // Apply food category filter
    function applyOrderCategoryFilter() {

        const grid = document.getElementById("order-food-grid");

        if (!grid) return;

        const activeButton =
            document.querySelector(".order-category.active");

        const selectedCategory = activeButton
            ? activeButton.dataset.category || "all"
            : "all";

        grid.querySelectorAll(".order-food-card").forEach(
            function (card) {

                const matches =
                    selectedCategory === "all" ||
                    card.dataset.category === selectedCategory;

                card.hidden = !matches;
            }
        );
    }


    // Read selected food and quantities
    function getSelectedOrderItems() {

        const selected = [];

        const inputs = document.querySelectorAll(
            "#order-food-grid .order-quantity"
        );

        inputs.forEach(function (input) {

            const quantity = Number(input.value);

            if (quantity > 0) {

                const foodId = Number(input.dataset.foodId);

                const food = orderMenuItems.find(
                    function (item) {
                        return Number(item.foodId) === foodId;
                    }
                );

                if (food) {

                    selected.push({
                        foodId: foodId,
                        quantity: quantity,
                        food: food
                    });
                }
            }
        });

        return selected;
    }


    // Display selected items and billing values returned by the C++ backend.
    // JavaScript only sends food IDs/quantities and renders the API response.
    async function renderOrderSummary() {

        const container = document.getElementById("selected-items");
        if (!container) return;

        const selected = getSelectedOrderItems();
        const requestId = ++orderPreviewRequestId;
        container.replaceChildren();

        function setBillValues(subtotal, discount, gst, grandTotal) {
            document.getElementById("order-subtotal").textContent =
                "Rs. " + formatAmount(subtotal);
            document.getElementById("order-discount").textContent =
                "Rs. " + formatAmount(discount);
            document.getElementById("order-gst").textContent =
                "Rs. " + formatAmount(gst);
            document.getElementById("order-total").textContent =
                "Rs. " + formatAmount(grandTotal);
        }

        function showMessage(message, className) {
            const messageElement = document.createElement("p");
            messageElement.className = className || "empty-order";
            messageElement.textContent = message;
            container.replaceChildren(messageElement);
        }

        if (selected.length === 0) {
            const empty = document.createElement("div");
            empty.className = "empty-order";

            const icon = document.createElement("span");
            icon.textContent = "🛒";

            const heading = document.createElement("h3");
            heading.textContent = "No Items Selected";

            const description = document.createElement("p");
            description.textContent =
                "Select food items to create an order.";

            empty.append(icon, heading, description);
            container.appendChild(empty);
            setBillValues(0, 0, 0, 0);
            return;
        }

        showMessage("Calculating bill from C++ backend...", "order-preview-loading");

        const customerInput = document.getElementById("customerName");
        // Send the raw input; C++ trims it and supplies the preview-only fallback.
        const customerName = customerInput ? customerInput.value : "";

        const previewRequest = {
            customerName: customerName,
            items: selected.map(function (item) {
                return {
                    foodId: item.foodId,
                    quantity: item.quantity
                };
            })
        };

        try {
            const result = await apiRequest("/api/billing/preview", {
                method: "POST",
                body: previewRequest
            });

            // Ignore an older response if the user changed quantities again.
            if (requestId !== orderPreviewRequestId) return;

            const previewItems = result.order && Array.isArray(result.order.items)
                ? result.order.items
                : [];

            container.replaceChildren();

            if (previewItems.length === 0) {
                showMessage("No items returned by billing preview.");
            } else {
                previewItems.forEach(function (item) {
                    const row = document.createElement("div");
                    row.className = "order-summary-item";

                    const info = document.createElement("div");
                    info.className = "order-item-info";

                    const name = document.createElement("h4");
                    name.className = "order-item-name";
                    name.textContent = item.foodName || "Food item";

                    const details = document.createElement("p");
                    details.className = "order-item-meta";
                    details.textContent =
                        item.quantity + " x Rs. " + formatAmount(item.unitPrice);

                    info.append(name, details);

                    const price = document.createElement("strong");
                    price.className = "order-item-total";
                    price.textContent =
                        "Rs. " + formatAmount(item.itemTotal);

                    row.append(info, price);
                    container.appendChild(row);
                });
            }

            // These four values are calculated by RestaurantBill in C++.
            setBillValues(
                result.subtotal,
                result.discount,
                result.gst,
                result.grandTotal
            );

        } catch (error) {
            if (requestId !== orderPreviewRequestId) return;

            showMessage(
                "Unable to calculate bill preview: " + error.message,
                "order-preview-error"
            );
            setBillValues(0, 0, 0, 0);
            console.error("Billing preview failed:", error.message);
        }
    }


    // Display C++ validation/API feedback in a clear inline panel.
    // JavaScript presents the message only; validation rules remain in C++.
    function showOrderFormFeedback(message, type) {
        const button = document.getElementById("create-order-btn");
        if (!button) return;

        let panel = document.getElementById("order-form-feedback");
        if (!panel) {
            panel = document.createElement("div");
            panel.id = "order-form-feedback";
            panel.setAttribute("role", type === "success" ? "status" : "alert");
            panel.setAttribute("aria-live", "polite");
            button.parentNode.insertBefore(panel, button);
        }

        const isSuccess = type === "success";
        panel.style.cssText = [
            "display:flex",
            "align-items:flex-start",
            "gap:10px",
            "width:100%",
            "box-sizing:border-box",
            "margin:0 0 14px",
            "padding:13px 15px",
            "border:1px solid " + (isSuccess ? "#a7d7b5" : "#f0b4b4"),
            "border-left:4px solid " + (isSuccess ? "#238344" : "#c62828"),
            "border-radius:9px",
            "background:" + (isSuccess ? "#effaf2" : "#fff3f3"),
            "color:" + (isSuccess ? "#176b35" : "#8b1e1e"),
            "font:500 14px/1.5 Arial,sans-serif"
        ].join(";");

        const icon = document.createElement("span");
        icon.textContent = isSuccess ? "✓" : "⚠";
        icon.style.cssText = "font-size:17px;font-weight:700;line-height:1.3;flex:0 0 auto;";

        const text = document.createElement("span");
        text.textContent = message;

        panel.replaceChildren(icon, text);
    }

    function clearOrderFormFeedback() {
        const panel = document.getElementById("order-form-feedback");
        if (panel) panel.remove();
    }

    // Submit order to C++ backend
    async function placeNewOrder() {

        const customerInput =
            document.getElementById("customerName");

        const button =
            document.getElementById("create-order-btn");

        if (!customerInput || !button) return;

        // Customer-name trimming and validation are handled by the C++ backend.
        const customerName = customerInput.value;
        clearOrderFormFeedback();

        // Customer name validation is authoritative in the C++ backend.
        // Send the entered value and display the backend's validation error if rejected.

        const selected = getSelectedOrderItems();

        // The C++ parseOrderRequest() enforces that an order contains
        // at least one valid food item. Keep JavaScript focused on
        // collecting the selected items and submitting the API request.

        const orderData = {

            customerName: customerName,

            items: selected.map(function (item) {

                return {
                    foodId: item.foodId,
                    quantity: item.quantity
                };

            })

        };

        button.disabled = true;

        button.textContent = "Saving Order...";

        try {

            const result = await apiRequest("/api/orders", {

                method: "POST",

                body: orderData

            });

            const order = result.order;
            clearOrderFormFeedback();

            alert(
                "Order created successfully!\n\n" +
                "Order ID: #" + order.orderId + "\n" +
                "Customer: " + order.customerName + "\n" +
                "Subtotal: Rs. " + formatAmount(order.subtotal) + "\n" +
                "Status: " + order.status + "\n\n" +
                "Bill will be generated when order is Completed."
            );

            // Reset form after successful order creation
            customerInput.value = "";

            document.querySelectorAll(
                "#order-food-grid .order-quantity"
            ).forEach(function (input) {

                input.value = "0";

            });

            renderOrderSummary();

            console.log(
                "FoodPoint order created:",
                order.orderId
            );

        } catch (error) {

            showOrderFormFeedback(error.message, "error");

            console.error(
                "Order creation failed:",
                error.message
            );

        } finally {

            button.disabled = false;

            button.textContent = "Place Order";
        }
    }


    // Setup New Order page events
    function setupOrderEvents() {

        const grid = document.getElementById("order-food-grid");

        if (!grid) return;

        document.querySelectorAll(".order-category").forEach(
            function (button) {

                button.addEventListener("click", function () {

                    document.querySelectorAll(
                        ".order-category"
                    ).forEach(function (item) {

                        item.classList.remove("active");

                    });

                    button.classList.add("active");

                    applyOrderCategoryFilter();
                });
            }
        );

        grid.addEventListener("input", function (event) {

            if (event.target.classList.contains("order-quantity")) {

                renderOrderSummary();
            }
        });

        document.getElementById("create-order-btn")
            ?.addEventListener("click", placeNewOrder);

        loadOrderMenu();
    }


    // ==========================================
    // STEP 14.5 - ALL ORDERS INTEGRATION
    // ==========================================

    let allOrdersData = [];
    let allOrderStatuses = [];

    // Load orders, statistics and allowed status options from C++.
    async function loadAllOrders() {
        const tableBody = document.getElementById(
            "all-orders-table-body"
        );

        if (!tableBody) return;

        try {
            const result = await apiRequest("/api/orders");

            allOrdersData = result.orders || [];
            allOrderStatuses = Array.isArray(result.allowedStatuses)
                ? result.allowedStatuses
                : [];

            renderAllOrders(allOrdersData);
            updateOrderStatistics(result);

            console.log(
                "All orders loaded:",
                allOrdersData.length
            );

        } catch (error) {
            console.error(
                "All orders loading failed:",
                error.message
            );

            tableBody.replaceChildren();

            const row = document.createElement("tr");
            const cell = createCell(
                "Unable to load orders. Check backend server."
            );

            cell.colSpan = 7;
            row.appendChild(cell);
            tableBody.appendChild(row);
        }
    }


    // Display statistics received from C++; no order totals are calculated here.
    function updateOrderStatistics(summary) {
        const totalElement = document.getElementById(
            "all-total-orders"
        );

        const completedElement = document.getElementById(
            "all-completed-orders"
        );

        const pendingElement = document.getElementById(
            "all-pending-orders"
        );

        const subtotalElement = document.getElementById(
            "all-completed-revenue"
        );

        if (totalElement) {
            totalElement.textContent = Number(summary.count || 0);
        }

        if (completedElement) {
            completedElement.textContent = Number(summary.completedOrders || 0);
        }

        if (pendingElement) {
            pendingElement.textContent = Number(summary.pendingOrders || 0);
        }

        if (subtotalElement) {
            subtotalElement.textContent =
                "Rs. " + formatAmount(summary.completedSubtotal || 0);
        }
    }

    // Render orders table
    function renderAllOrders(orders) {
        const tableBody = document.getElementById(
            "all-orders-table-body"
        );

        if (!tableBody) return;

        tableBody.replaceChildren();

        if (!orders || orders.length === 0) {
            const row = document.createElement("tr");
            const cell = createCell("No orders found.");

            cell.colSpan = 7;
            row.appendChild(cell);
            tableBody.appendChild(row);

            updateOrdersFooter(0);
            return;
        }

        orders.forEach(function (order) {
            const row = document.createElement("tr");

            // Order ID
            const idCell = createCell("#" + order.orderId);
            idCell.className = "order-id";

            // Customer
            const customerCell = createCell(
                order.customerName || "N/A"
            );

            // Date is not currently provided by backend
            const dateCell = createCell("Not recorded");

            // Total items
            const itemsCell = createCell(
                order.totalItems + " Items"
            );

            // Actual subtotal returned by backend
            const amountCell = createCell(
                "Rs. " + formatAmount(order.subtotal)
            );

            amountCell.className = "amount";

            // Status badge
            const statusCell = document.createElement("td");

            const badge = document.createElement("span");

            const status = order.status || "Pending";

            badge.className =
                "order-status " +
                status.toLowerCase() + "-status";

            badge.textContent = status;

            statusCell.appendChild(badge);

            // Action buttons
            const actionCell = document.createElement("td");

            const viewButton = document.createElement("button");

            viewButton.type = "button";
            viewButton.className = "view-btn";
            viewButton.textContent = "View";

            viewButton.addEventListener("click", function () {
                viewOrderDetails(order.orderId);
            });

            const statusSelect = document.createElement("select");

            statusSelect.className = "status-update-select";

            if (allOrderStatuses.length > 0) {
                allOrderStatuses.forEach(function (value) {
                    const option = document.createElement("option");

                    option.value = value;
                    option.textContent = value;

                    if (value === status) {
                        option.selected = true;
                    }

                    statusSelect.appendChild(option);
                });
            } else {
                const option = document.createElement("option");
                option.value = "";
                option.textContent = "Statuses unavailable";
                option.selected = true;
                option.disabled = true;
                statusSelect.appendChild(option);
            }

            const updateButton = document.createElement("button");

            updateButton.type = "button";
            updateButton.className = "view-btn";
            updateButton.textContent = "Update";
            updateButton.disabled = allOrderStatuses.length === 0;

            updateButton.addEventListener("click", function () {
                updateOrderStatus(
                    order.orderId,
                    statusSelect.value,
                    updateButton
                );
            });

            actionCell.append(
                viewButton,
                statusSelect,
                updateButton
            );

            row.append(
                idCell,
                customerCell,
                dateCell,
                itemsCell,
                amountCell,
                statusCell,
                actionCell
            );

            tableBody.appendChild(row);
        });

        updateOrdersFooter(orders.length);
    }


    // Show selected order details
    function viewOrderDetails(orderId) {
        const order = allOrdersData.find(function (item) {
            return Number(item.orderId) === Number(orderId);
        });

        if (!order) return;

        let details =
            "Order ID: #" + order.orderId + "\n" +
            "Customer: " + order.customerName + "\n" +
            "Status: " + order.status + "\n" +
            "Subtotal: Rs. " +
            formatAmount(order.subtotal) + "\n\n" +
            "ORDER ITEMS\n";

        (order.items || []).forEach(function (item) {
            details +=
                "\n" + item.foodName +
                "\nQuantity: " + item.quantity +
                "\nUnit Price: Rs. " +
                formatAmount(item.unitPrice) +
                "\nItem Total: Rs. " +
                formatAmount(item.itemTotal) + "\n";
        });

        alert(details);
    }


    // Update order status through C++ API
    async function updateOrderStatus(
        orderId,
        newStatus,
        button
    ) {
        const order = allOrdersData.find(function (item) {
            return Number(item.orderId) === Number(orderId);
        });

        if (!order) {
            return;
        }

        // The C++ RestaurantManager rejects attempts to set the current status again.
        // Let the backend enforce this business rule and display its response.

        const message =
            "Update Order #" + orderId +
            " status from " + order.status +
            " to " + newStatus + "?";

        if (!confirm(message)) return;

        button.disabled = true;

        try {
            await apiRequest(
                "/api/orders/" + orderId + "/status",
                {
                    method: "PUT",
                    body: {
                        status: newStatus
                    }
                }
            );

            alert(
                "Order #" + orderId +
                " status updated successfully."
            );

            // Reload actual data from backend
            await loadAllOrders();

            // Refresh dashboard statistics too
            await loadDashboard();

        } catch (error) {
            alert(
                "Status update failed:\n" + error.message
            );

            console.error(
                "Order status update failed:",
                error.message
            );

        } finally {
            button.disabled = false;
        }
    }


    // Search and status filtering
    function applyAllOrdersFilters() {
        const searchInput = document.getElementById(
            "orders-search"
        );

        const statusFilter = document.getElementById(
            "orders-status-filter"
        );

        const searchTerm = searchInput
            ? searchInput.value.trim().toLowerCase()
            : "";

        const selectedStatus = statusFilter
            ? statusFilter.value.toLowerCase()
            : "all";

        const filteredOrders = allOrdersData.filter(
            function (order) {
                const orderId = String(order.orderId);
                const customer = String(
                    order.customerName || ""
                ).toLowerCase();

                const matchesSearch =
                    orderId.includes(searchTerm) ||
                    customer.includes(searchTerm);

                const matchesStatus =
                    selectedStatus === "all" ||
                    String(order.status).toLowerCase() ===
                    selectedStatus;

                return matchesSearch && matchesStatus;
            }
        );

        renderAllOrders(filteredOrders);
    }


    // Update footer count
    function updateOrdersFooter(count) {
        const footer = document.getElementById(
            "orders-showing-count"
        );

        if (footer) {
            footer.textContent =
                "Showing " + count + " orders";
        }
    }


    // Setup All Orders page events
    function setupAllOrdersEvents() {
        if (!document.getElementById(
            "all-orders-table-body"
        )) {
            return;
        }

        document.getElementById("orders-search")
            ?.addEventListener(
                "input",
                applyAllOrdersFilters
            );

        document.getElementById("orders-status-filter")
            ?.addEventListener(
                "change",
                applyAllOrdersFilters
            );

        loadAllOrders();
    }

    window.FoodPointAPI = {
        baseUrl: API_BASE_URL,
        request: apiRequest,
        checkConnection: checkConnection
    };

    document.addEventListener("DOMContentLoaded", function () {
        checkConnection().catch(function (error) {
            console.error("FoodPoint backend connection failed:", error.message);
        });
        loadDashboard();
        setupMenuEvents();
        setupOrderEvents();
        setupAllOrdersEvents();
    });
})();
