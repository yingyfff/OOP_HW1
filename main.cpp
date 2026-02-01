#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <unordered_map>
#include <algorithm>
#include <stdexcept>
#include <iomanip>

using namespace std;

// ---------- Promotions ----------
class Promotion {
public:
    virtual ~Promotion() = default;
    virtual double apply(double price) const = 0;
    virtual string description() const = 0;
};

class PercentOffPromotion : public Promotion {
private:
    double percent; // e.g., 20 => 20% off
public:
    explicit PercentOffPromotion(double p) : percent(p) {}
    double apply(double price) const override {
        return price * (1.0 - percent / 100.0);
    }
    string description() const override {
        return to_string((int)percent) + "% OFF";
    }
};

// ---------- Discount Policy ----------
class DiscountPolicy {
public:
    virtual ~DiscountPolicy() = default;
    virtual double teamDiscount(int players, double subtotal) const = 0;
};

class SoccerTeamDiscountPolicy : public DiscountPolicy {
public:
    double teamDiscount(int players, double subtotal) const override {
        if (players >= 10) return subtotal * 0.85;
        if (players >= 5)  return subtotal * 0.90;
        return subtotal;
    }
};

// ---------- Product Base (Abstraction + Inheritance) ----------
class Product {
protected:
    int id;
    string name;
    double price;
    int stock;
    shared_ptr<Promotion> promotion; // optional
public:
    Product(int pid, string n, double p, int s)
        : id(pid), name(std::move(n)), price(p), stock(s), promotion(nullptr) {}

    virtual ~Product() = default;

    int getId() const { return id; }
    const string& getName() const { return name; }
    double getPrice() const { return price; }
    int getStock() const { return stock; }

    void setPromotion(shared_ptr<Promotion> promo) { promotion = std::move(promo); }

    bool isAvailable() const { return stock > 0; }

    void sell(int qty) {
        if (qty <= 0) throw runtime_error("Quantity must be positive.");
        if (qty > stock) throw runtime_error("Insufficient stock for: " + name);
        stock -= qty;
    }

    void restock(int qty) {
        if (qty <= 0) throw runtime_error("Quantity must be positive.");
        stock += qty;
    }

    double unitPriceAfterPromo() const {
        if (!promotion) return price;
        return promotion->apply(price);
    }

    virtual string info() const {
        string promoStr = promotion ? (" | Promo: " + promotion->description()) : "";
        // basic info
        return "[" + to_string(id) + "] " + name + " - $" + to_string(price) +
               " (Stock: " + to_string(stock) + ")" + promoStr;
    }
};

// ---------- Specific Products ----------
class VolleyballBall : public Product {
private:
    string material;
    string size;
public:
    VolleyballBall(int pid, string n, double p, int s, string m, string sz)
        : Product(pid, std::move(n), p, s), material(std::move(m)), size(std::move(sz)) {}

    string info() const override {
        return Product::info() + " | Material: " + material + ", Size: " + size;
    }
};

class VolleyballNet : public Product {
private:
    string netType; // training/professional
public:
    VolleyballNet(int pid, string n, double p, int s, string nt)
        : Product(pid, std::move(n), p, s), netType(std::move(nt)) {}

    string info() const override {
        return Product::info() + " | NetType: " + netType;
    }
};

class Paddle : public Product {
private:
    string style;
public:
    Paddle(int pid, string n, double p, int s, string st)
        : Product(pid, std::move(n), p, s), style(std::move(st)) {}

    string info() const override {
        return Product::info() + " | Style: " + style;
    }
};

class TTBall : public Product {
private:
    int starRating;
public:
    TTBall(int pid, string n, double p, int s, int stars)
        : Product(pid, std::move(n), p, s), starRating(stars) {}

    string info() const override {
        return Product::info() + " | Stars: " + to_string(starRating);
    }
};

class TTTable : public Product {
private:
    string material;
public:
    TTTable(int pid, string n, double p, int s, string mat)
        : Product(pid, std::move(n), p, s), material(std::move(mat)) {}

    string info() const override {
        return Product::info() + " | TableMaterial: " + material;
    }
};

class Tent : public Product {
private:
    string size;
    string durability;
    string weatherRating;
public:
    Tent(int pid, string n, double p, int s, string sz, string dur, string wr)
        : Product(pid, std::move(n), p, s),
          size(std::move(sz)), durability(std::move(dur)), weatherRating(std::move(wr)) {}

    string info() const override {
        return Product::info() + " | Size: " + size + ", Durability: " + durability + ", Weather: " + weatherRating;
    }
};

class SleepingBag : public Product {
private:
    string tempRating;
    string fillMaterial;
public:
    SleepingBag(int pid, string n, double p, int s, string tr, string fm)
        : Product(pid, std::move(n), p, s),
          tempRating(std::move(tr)), fillMaterial(std::move(fm)) {}

    string info() const override {
        return Product::info() + " | Temp: " + tempRating + ", Fill: " + fillMaterial;
    }
};

class PortableStove : public Product {
private:
    string fuelType;
    int burnerCount;
public:
    PortableStove(int pid, string n, double p, int s, string ft, int bc)
        : Product(pid, std::move(n), p, s),
          fuelType(std::move(ft)), burnerCount(bc) {}

    string info() const override {
        return Product::info() + " | Fuel: " + fuelType + ", Burners: " + to_string(burnerCount);
    }
};

class SoccerBall : public Product {
private:
    string material;
public:
    SoccerBall(int pid, string n, double p, int s, string m)
        : Product(pid, std::move(n), p, s), material(std::move(m)) {}

    string info() const override {
        return Product::info() + " | Material: " + material;
    }
};

class GoalNet : public Product {
private:
    string netSize;
public:
    GoalNet(int pid, string n, double p, int s, string ns)
        : Product(pid, std::move(n), p, s), netSize(std::move(ns)) {}

    string info() const override {
        return Product::info() + " | NetSize: " + netSize;
    }
};

// ---------- Category ----------
class Category {
private:
    string name;
    Category* parent; // non-owning
    vector<unique_ptr<Category>> subcategories;
    vector<shared_ptr<Product>> products;

public:
    explicit Category(string n, Category* p = nullptr)
        : name(std::move(n)), parent(p) {}

    const string& getName() const { return name; }

    Category* addSubcategory(const string& subName) {
        subcategories.push_back(make_unique<Category>(subName, this));
        return subcategories.back().get();
    }

    void addProduct(const shared_ptr<Product>& p) {
        products.push_back(p);
    }

    void listProducts(bool recursive = true) const {
        for (const auto& p : products) {
            cout << p->info() << "\n";
        }
        if (recursive) {
            for (const auto& sub : subcategories) {
                sub->listProducts(true);
            }
        }
    }
};

// ---------- Inventory ----------
class Inventory {
private:
    unordered_map<int, shared_ptr<Product>> productsById;
    vector<unique_ptr<Category>> roots;

public:
    Category* addRootCategory(const string& name) {
        roots.push_back(make_unique<Category>(name));
        return roots.back().get();
    }

    void addProduct(const shared_ptr<Product>& p, Category* c) {
        if (!c) throw runtime_error("Category is null.");
        if (productsById.count(p->getId())) throw runtime_error("Duplicate product id.");
        productsById[p->getId()] = p;
        c->addProduct(p);
    }

    shared_ptr<Product> getProduct(int pid) const {
        auto it = productsById.find(pid);
        if (it == productsById.end()) throw runtime_error("Unknown product id.");
        return it->second;
    }

    vector<shared_ptr<Product>> search(const string& keyword) const {
        vector<shared_ptr<Product>> result;
        string k = keyword;
        transform(k.begin(), k.end(), k.begin(), ::tolower);

        for (const auto& kv : productsById) {
            string n = kv.second->getName();
            transform(n.begin(), n.end(), n.begin(), ::tolower);
            if (n.find(k) != string::npos) result.push_back(kv.second);
        }
        return result;
    }

    void sell(int pid, int qty) const {
        getProduct(pid)->sell(qty);
    }

    void restock(int pid, int qty) const {
        getProduct(pid)->restock(qty);
    }
};

// ---------- Cart / Pricing / Setup Checking ----------
class ShoppingCart {
private:
    vector<pair<int,int>> items; // (productId, qty)
public:
    void addItem(int productId, int qty) {
        if (qty <= 0) throw runtime_error("Quantity must be positive.");
        items.push_back({productId, qty});
    }
    const vector<pair<int,int>>& getItems() const { return items; }
};

class PricingEngine {
private:
    shared_ptr<DiscountPolicy> discountPolicy;
public:
    explicit PricingEngine(shared_ptr<DiscountPolicy> dp) : discountPolicy(std::move(dp)) {}

    double computeSubtotal(const ShoppingCart& cart, const Inventory& inv) const {
        double subtotal = 0.0;
        for (auto [pid, qty] : cart.getItems()) {
            auto p = inv.getProduct(pid);
            subtotal += p->unitPriceAfterPromo() * qty;
        }
        return subtotal;
    }

    double computeTotal(const ShoppingCart& cart, const Inventory& inv, int soccerPlayers = 0) const {
        double subtotal = computeSubtotal(cart, inv);
        return discountPolicy->teamDiscount(soccerPlayers, subtotal);
    }
};

class SetupChecker {
public:
    static bool canMakeTableTennisSet(const Inventory& inv, int paddles=2, int balls=1, int tables=1) {
        int paddleStock = 0, ballStock = 0, tableStock = 0;

        // Since inventory stores by base ptr, use name heuristic or dynamic_cast
        // Here we use dynamic_cast:
        // iterate over known ids is not possible directly; in a real design we'd store an iterable list.
        // For demo, we check a fixed set of IDs.
        vector<int> idsToCheck = {201, 202, 203};

        for (int id : idsToCheck) {
            auto p = inv.getProduct(id);
            if (dynamic_cast<Paddle*>(p.get()))  paddleStock += p->getStock();
            if (dynamic_cast<TTBall*>(p.get()))  ballStock += p->getStock();
            if (dynamic_cast<TTTable*>(p.get())) tableStock += p->getStock();
        }
        return paddleStock >= paddles && ballStock >= balls && tableStock >= tables;
    }
};

// ---------- Demo main ----------
int main() {
    try {
        Inventory inv;

        // Categories
        Category* indoor = inv.addRootCategory("Indoor Sports");
        Category* outdoor = inv.addRootCategory("Outdoor Sports");

        Category* volleyball = indoor->addSubcategory("Volleyball");
        Category* tableTennis = indoor->addSubcategory("Table Tennis");

        Category* camping = outdoor->addSubcategory("Camping");
        Category* soccer = outdoor->addSubcategory("Soccer");

        // Promotions
        auto vbPromo = make_shared<PercentOffPromotion>(20);

        // Add products
        auto vbBall = make_shared<VolleyballBall>(101, "Pro Volleyball", 29.99, 10, "Leather", "Size 5");
        vbBall->setPromotion(vbPromo);
        inv.addProduct(vbBall, volleyball);

        auto vbNet = make_shared<VolleyballNet>(102, "Training Net", 49.99, 5, "Training");
        vbNet->setPromotion(vbPromo);
        inv.addProduct(vbNet, volleyball);

        inv.addProduct(make_shared<Paddle>(201, "Carbon Paddle", 39.99, 4, "Shakehand"), tableTennis);
        inv.addProduct(make_shared<TTBall>(202, "3-Star Balls (6-pack)", 6.99, 2, 3), tableTennis);
        inv.addProduct(make_shared<TTTable>(203, "Indoor TT Table", 249.99, 1, "MDF"), tableTennis);

        inv.addProduct(make_shared<Tent>(301, "2-Person Tent", 119.99, 3, "2-person", "High", "Rain/Wind"), camping);
        inv.addProduct(make_shared<SleepingBag>(302, "Sleeping Bag -10C", 79.99, 6, "-10C", "Synthetic"), camping);
        inv.addProduct(make_shared<PortableStove>(303, "Portable Stove", 34.99, 4, "Propane", 1), camping);

        inv.addProduct(make_shared<SoccerBall>(401, "Match Soccer Ball", 24.99, 20, "PU"), soccer);
        inv.addProduct(make_shared<GoalNet>(402, "Goal Net (Full Size)", 89.99, 2, "Full Size"), soccer);

        cout << "=== Browse Indoor Sports (recursive) ===\n";
        indoor->listProducts(true);

        cout << "\n=== Search: 'net' ===\n";
        for (auto& p : inv.search("net")) {
            cout << p->info() << "\n";
        }

        cout << "\n=== Table Tennis Setup Check (2 paddles, 1 balls, 1 table) ===\n";
        cout << boolalpha << "Can setup full game: " << SetupChecker::canMakeTableTennisSet(inv) << "\n";

        ShoppingCart cart;
        cart.addItem(101, 2);   // promo applies
        cart.addItem(401, 10);  // team purchase context

        PricingEngine pricing(make_shared<SoccerTeamDiscountPolicy>());
        double subtotal = pricing.computeSubtotal(cart, inv);
        double total = pricing.computeTotal(cart, inv, 10);

        cout << fixed << setprecision(2);
        cout << "\n=== Checkout Pricing ===\n";
        cout << "Subtotal (with promos): $" << subtotal << "\n";
        cout << "Total (soccer team discount, players=10): $" << total << "\n";

        // Perform sale
        for (auto [pid, qty] : cart.getItems()) {
            inv.sell(pid, qty);
        }

        cout << "\n=== After Checkout Stock Update ===\n";
        cout << inv.getProduct(101)->info() << "\n";
        cout << inv.getProduct(401)->info() << "\n";

    } catch (const exception& ex) {
        cerr << "Error: " << ex.what() << "\n";
        return 1;
    }
    return 0;
}
