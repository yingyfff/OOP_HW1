from __future__ import annotations
from dataclasses import dataclass
from typing import Dict, List, Optional, Tuple, Protocol


# ---------- Promotions ----------
class Promotion(Protocol):
    def apply(self, price: float) -> float: ...
    def description(self) -> str: ...


@dataclass
class PercentOffPromotion:
    percent: float  # e.g., 20 means 20% off

    def apply(self, price: float) -> float:
        return price * (1.0 - self.percent / 100.0)

    def description(self) -> str:
        return f"{self.percent:.0f}% OFF"


# ---------- Discount policy ----------
class DiscountPolicy(Protocol):
    def team_discount(self, players: int, subtotal: float) -> float: ...


class SoccerTeamDiscountPolicy:
    """
    Example policy:
      players >= 10 => 15% off
      players >= 5  => 10% off
      else          => 0%
    """
    def team_discount(self, players: int, subtotal: float) -> float:
        if players >= 10:
            return subtotal * 0.85
        if players >= 5:
            return subtotal * 0.90
        return subtotal


# ---------- Core Domain ----------
class Product:
    def __init__(self, pid: int, name: str, price: float, stock: int = 0,
                 promotion: Optional[Promotion] = None) -> None:
        self._id = pid
        self._name = name
        self._price = price
        self._stock = stock
        self._promotion = promotion

    # Encapsulation via read-only properties (and controlled updates)
    @property
    def id(self) -> int:
        return self._id

    @property
    def name(self) -> str:
        return self._name

    @property
    def price(self) -> float:
        return self._price

    @property
    def stock(self) -> int:
        return self._stock

    @property
    def promotion(self) -> Optional[Promotion]:
        return self._promotion

    def set_promotion(self, promo: Optional[Promotion]) -> None:
        self._promotion = promo

    def is_available(self) -> bool:
        return self._stock > 0

    def sell(self, qty: int) -> None:
        if qty <= 0:
            raise ValueError("Quantity must be positive.")
        if qty > self._stock:
            raise ValueError(f"Insufficient stock for {self._name}. Requested={qty}, Stock={self._stock}")
        self._stock -= qty

    def restock(self, qty: int) -> None:
        if qty <= 0:
            raise ValueError("Quantity must be positive.")
        self._stock += qty

    def unit_price_after_promo(self) -> float:
        if self._promotion is None:
            return self._price
        return self._promotion.apply(self._price)

    def info(self) -> str:
        promo = f" | Promo: {self._promotion.description()}" if self._promotion else ""
        return f"[{self._id}] {self._name} - ${self._price:.2f} (Stock: {self._stock}){promo}"


# ---------- Specific Products (Inheritance) ----------
class VolleyballBall(Product):
    def __init__(self, pid: int, name: str, price: float, stock: int, material: str, size: str,
                 promotion: Optional[Promotion] = None) -> None:
        super().__init__(pid, name, price, stock, promotion)
        self.material = material
        self.size = size

    def info(self) -> str:
        return super().info() + f" | Material: {self.material}, Size: {self.size}"


class VolleyballNet(Product):
    def __init__(self, pid: int, name: str, price: float, stock: int, net_type: str,
                 promotion: Optional[Promotion] = None) -> None:
        super().__init__(pid, name, price, stock, promotion)
        self.net_type = net_type

    def info(self) -> str:
        return super().info() + f" | NetType: {self.net_type}"


class Paddle(Product):
    def __init__(self, pid: int, name: str, price: float, stock: int, style: str) -> None:
        super().__init__(pid, name, price, stock)
        self.style = style

    def info(self) -> str:
        return super().info() + f" | Style: {self.style}"


class TTBall(Product):
    def __init__(self, pid: int, name: str, price: float, stock: int, star_rating: int) -> None:
        super().__init__(pid, name, price, stock)
        self.star_rating = star_rating

    def info(self) -> str:
        return super().info() + f" | Stars: {self.star_rating}"


class TTTable(Product):
    def __init__(self, pid: int, name: str, price: float, stock: int, material: str) -> None:
        super().__init__(pid, name, price, stock)
        self.material = material

    def info(self) -> str:
        return super().info() + f" | TableMaterial: {self.material}"


class Tent(Product):
    def __init__(self, pid: int, name: str, price: float, stock: int, size: str, durability: str, weather_rating: str) -> None:
        super().__init__(pid, name, price, stock)
        self.size = size
        self.durability = durability
        self.weather_rating = weather_rating

    def info(self) -> str:
        return super().info() + f" | Size: {self.size}, Durability: {self.durability}, Weather: {self.weather_rating}"


class SleepingBag(Product):
    def __init__(self, pid: int, name: str, price: float, stock: int, temp_rating: str, fill_material: str) -> None:
        super().__init__(pid, name, price, stock)
        self.temp_rating = temp_rating
        self.fill_material = fill_material

    def info(self) -> str:
        return super().info() + f" | Temp: {self.temp_rating}, Fill: {self.fill_material}"


class PortableStove(Product):
    def __init__(self, pid: int, name: str, price: float, stock: int, fuel_type: str, burner_count: int) -> None:
        super().__init__(pid, name, price, stock)
        self.fuel_type = fuel_type
        self.burner_count = burner_count

    def info(self) -> str:
        return super().info() + f" | Fuel: {self.fuel_type}, Burners: {self.burner_count}"


class SoccerBall(Product):
    def __init__(self, pid: int, name: str, price: float, stock: int, material: str) -> None:
        super().__init__(pid, name, price, stock)
        self.material = material

    def info(self) -> str:
        return super().info() + f" | Material: {self.material}"


class GoalNet(Product):
    def __init__(self, pid: int, name: str, price: float, stock: int, net_size: str) -> None:
        super().__init__(pid, name, price, stock)
        self.net_size = net_size

    def info(self) -> str:
        return super().info() + f" | NetSize: {self.net_size}"


# ---------- Category / Inventory ----------
class Category:
    def __init__(self, name: str, parent: Optional["Category"] = None) -> None:
        self.name = name
        self.parent = parent
        self.subcategories: List["Category"] = []
        self.products: List[Product] = []

    def add_subcategory(self, c: "Category") -> None:
        self.subcategories.append(c)

    def add_product(self, p: Product) -> None:
        self.products.append(p)

    def list_products(self, recursive: bool = True) -> List[Product]:
        result = list(self.products)
        if recursive:
            for sub in self.subcategories:
                result.extend(sub.list_products(recursive=True))
        return result


class Inventory:
    def __init__(self) -> None:
        self.products_by_id: Dict[int, Product] = {}
        self.root_categories: List[Category] = []

    def add_category(self, c: Category) -> None:
        self.root_categories.append(c)

    def add_product(self, p: Product, c: Category) -> None:
        if p.id in self.products_by_id:
            raise ValueError(f"Duplicate product id: {p.id}")
        self.products_by_id[p.id] = p
        c.add_product(p)

    def get_product(self, pid: int) -> Product:
        if pid not in self.products_by_id:
            raise KeyError(f"Unknown product id: {pid}")
        return self.products_by_id[pid]

    def search(self, keyword: str) -> List[Product]:
        k = keyword.lower()
        return [p for p in self.products_by_id.values() if k in p.name.lower()]

    def sell(self, pid: int, qty: int) -> None:
        self.get_product(pid).sell(qty)

    def restock(self, pid: int, qty: int) -> None:
        self.get_product(pid).restock(qty)


# ---------- Cart / Pricing / Setup Checking ----------
class ShoppingCart:
    def __init__(self) -> None:
        self._items: List[Tuple[int, int]] = []  # (product_id, qty)

    def add_item(self, product_id: int, qty: int) -> None:
        if qty <= 0:
            raise ValueError("Quantity must be positive.")
        self._items.append((product_id, qty))

    def remove_item(self, product_id: int) -> None:
        self._items = [(pid, q) for (pid, q) in self._items if pid != product_id]

    def clear(self) -> None:
        self._items.clear()

    def items_list(self) -> List[Tuple[int, int]]:
        return list(self._items)


class PricingEngine:
    def __init__(self, discount_policy: DiscountPolicy) -> None:
        self.discount_policy = discount_policy

    def compute_subtotal(self, cart: ShoppingCart, inv: Inventory) -> float:
        subtotal = 0.0
        for pid, qty in cart.items_list():
            p = inv.get_product(pid)
            subtotal += p.unit_price_after_promo() * qty
        return subtotal

    def compute_total(self, cart: ShoppingCart, inv: Inventory, soccer_players: int = 0) -> float:
        subtotal = self.compute_subtotal(cart, inv)
        # Apply soccer team discount at checkout-level (if applicable)
        return self.discount_policy.team_discount(soccer_players, subtotal)


class SetupChecker:
    @staticmethod
    def can_make_table_tennis_set(inv: Inventory, paddles: int = 2, balls: int = 1, tables: int = 1) -> bool:
        # Find total available items by type in inventory
        paddle_stock = sum(p.stock for p in inv.products_by_id.values() if isinstance(p, Paddle))
        ball_stock = sum(p.stock for p in inv.products_by_id.values() if isinstance(p, TTBall))
        table_stock = sum(p.stock for p in inv.products_by_id.values() if isinstance(p, TTTable))
        return paddle_stock >= paddles and ball_stock >= balls and table_stock >= tables


# ---------- Demo / "User interaction" ----------
def demo() -> None:
    inv = Inventory()

    # Categories
    indoor = Category("Indoor Sports")
    volleyball = Category("Volleyball", parent=indoor)
    table_tennis = Category("Table Tennis", parent=indoor)
    indoor.add_subcategory(volleyball)
    indoor.add_subcategory(table_tennis)

    outdoor = Category("Outdoor Sports")
    camping = Category("Camping", parent=outdoor)
    soccer = Category("Soccer", parent=outdoor)
    outdoor.add_subcategory(camping)
    outdoor.add_subcategory(soccer)

    inv.add_category(indoor)
    inv.add_category(outdoor)

    # Promotions
    vb_promo = PercentOffPromotion(20)

    # Add products
    inv.add_product(VolleyballBall(101, "Pro Volleyball", 29.99, 10, "Leather", "Size 5", vb_promo), volleyball)
    inv.add_product(VolleyballNet(102, "Training Net", 49.99, 5, "Training", vb_promo), volleyball)

    inv.add_product(Paddle(201, "Carbon Paddle", 39.99, 4, "Shakehand"), table_tennis)
    inv.add_product(TTBall(202, "3-Star Balls (6-pack)", 6.99, 2, 3), table_tennis)
    inv.add_product(TTTable(203, "Indoor TT Table", 249.99, 1, "MDF"), table_tennis)

    inv.add_product(Tent(301, "2-Person Tent", 119.99, 3, "2-person", "High", "Rain/Wind"), camping)
    inv.add_product(SleepingBag(302, "Sleeping Bag -10C", 79.99, 6, "-10C", "Synthetic"), camping)
    inv.add_product(PortableStove(303, "Portable Stove", 34.99, 4, "Propane", 1), camping)

    inv.add_product(SoccerBall(401, "Match Soccer Ball", 24.99, 20, "PU"), soccer)
    inv.add_product(GoalNet(402, "Goal Net (Full Size)", 89.99, 2, "Full Size"), soccer)

    print("=== Browse Indoor Sports (recursive) ===")
    for p in indoor.list_products(recursive=True):
        print(p.info())

    print("\n=== Search: 'net' ===")
    for p in inv.search("net"):
        print(p.info())

    print("\n=== Table Tennis Setup Check (need 2 paddles, 1 balls, 1 table) ===")
    print("Can setup full game:", SetupChecker.can_make_table_tennis_set(inv))

    cart = ShoppingCart()
    cart.add_item(101, 2)  # 2 volleyballs (promo applies)
    cart.add_item(401, 10) # 10 soccer balls (team purchase context)

    pricing = PricingEngine(SoccerTeamDiscountPolicy())
    subtotal = pricing.compute_subtotal(cart, inv)
    total = pricing.compute_total(cart, inv, soccer_players=10)

    print("\n=== Checkout Pricing ===")
    print(f"Subtotal (with promos): ${subtotal:.2f}")
    print(f"Total (soccer team discount, players=10): ${total:.2f}")

    # Perform sale (update inventory stock)
    for pid, qty in cart.items_list():
        inv.sell(pid, qty)

    print("\n=== After Checkout Stock Update ===")
    print(inv.get_product(101).info())
    print(inv.get_product(401).info())


if __name__ == "__main__":
    demo()
