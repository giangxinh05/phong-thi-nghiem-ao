#include <SFML/Graphics.hpp>
#include <cmath> // Để dùng hàm sqrt (căn bậc 2)

// Cấu hình vật lý 
const float GRAVITY = 0.5f;    // Trọng lực (kéo xuống)
const float K = 0.05f;         // Độ cứng lò xo (k): càng lớn lò xo càng cứng
const float MASS = 20.0f;      // Khối lượng vật nặng (m)
const float DAMPING = 0.995f;  // Lực cản không khí (để dao động tắt dần, = 1 là dao động vĩnh cửu)
const float REST_LENGTH = 200.0f; // Chiều dài tự nhiên của lò xo

int main() {
    // tạo cửa sổ
    sf::RenderWindow window(sf::VideoMode(800, 600), "VLYAO - Con Lac Lo Xo");
    window.setFramerateLimit(60); // giữ game chạy ổn định ở 60 FPS

    // đối tượng
    sf::Vector2f anchor(400, 50); // Điểm treo cố định (móc treo)
    sf::Vector2f bob(400, 350);   // Vị trí vật nặng (đang kéo giãn ra một chút so với 200)
    sf::Vector2f velocity(0, 0);  // Vận tốc ban đầu = 0

    // Hình vẽ
    sf::CircleShape bobShape(20); 
    bobShape.setFillColor(sf::Color::Cyan);
    bobShape.setOrigin(20, 20); //  tâm vẽ vào giữa hình tròn

    sf::CircleShape anchorShape(5);
    anchorShape.setFillColor(sf::Color::Red);
    anchorShape.setOrigin(5, 5);
    anchorShape.setPosition(anchor);

    // vòng lặp chính
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) window.close();
        }

        // vly
        
        // B1: tính vector từ điểm treo đến vật (khoảng cách & hướng)
        sf::Vector2f force = bob - anchor; 
        
        // B2: tính độ dài hiện tại của lò xo (Pythagore: căn(x^2 + y^2))
        float currentLength = std::sqrt(force.x * force.x + force.y * force.y);
        
        // B3: tính độ biến dạng (x = L - L0)
        float stretch = currentLength - REST_LENGTH;

        // B4: chuẩn hóa vector hướng (biến vector thành độ dài bằng 1 để chỉ hướng)
        sf::Vector2f direction = force / currentLength;

        // B5: định luật Hooke: F = -k * x
        // (lực kéo lò xo ngược hướng với chiều biến dạng)
        sf::Vector2f springForce = direction * (-K * stretch);

        // B6: định luật II newton (F = m*a -> a = F/m)
        sf::Vector2f acceleration = springForce / MASS;
        
        // cộng thêm trọng lực (gravity)
        acceleration.y += GRAVITY;

        // B7: cập nhật vận tốc (v = v0 + at)
        velocity += acceleration;
        velocity *= DAMPING; // Áp dụng lực cản để dao động chậm dần

        // B8: cập nhật vị trí (x = x0 + vt)
        bob += velocity;

        // đò họa
        window.clear(sf::Color(30, 30, 40)); // xóa màn hình bằng màu xám đen

        // vẽ dây lò xo (nối từ điểm treo đến vật)
        sf::Vertex line[] = {
            sf::Vertex(anchor, sf::Color::White),
            sf::Vertex(bob, sf::Color::White)
        };
        window.draw(line, 2, sf::Lines);

        // vẽ điểm treo và vật nặng
        window.draw(anchorShape);
        
        bobShape.setPosition(bob); // cập nhật vị trí hình vẽ theo vật lý
        window.draw(bobShape);

        window.display();
    }
    return 0;
}