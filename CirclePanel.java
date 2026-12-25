import javax.swing.*;
import java.awt.*;

public class CirclePanel extends JPanel {
    @Override
    protected void paintComponent(Graphics g) {
        super.paintComponent(g);
        Graphics2D g2d = (Graphics2D) g;

        // Enable anti-aliasing for smooth edges
        g2d.setRenderingHint(RenderingHints.KEY_ANTIALIASING, RenderingHints.VALUE_ANTIALIAS_ON);

        int centerX = 150;
        int centerY = 150;
        int radius = 80;

        // Top-left corner = (centerX - radius, centerY - radius)
        int x = centerX - radius;
        int y = centerY - radius;
        int diameter = radius * 2;

        // Draw filled circle
        g2d.setColor(Color.BLUE);
        g2d.fillOval(x, y, diameter, diameter);

        // Draw circle outline
        g2d.setColor(Color.BLACK);
        g2d.setStroke(new BasicStroke(3));
        g2d.drawOval(x, y, diameter, diameter);
    }

    public static void main(String[] args) {
        JFrame frame = new JFrame("Draw a Circle");
        frame.setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE);
        frame.setSize(320, 340);
        frame.add(new CirclePanel());
        frame.setLocationRelativeTo(null);
        frame.setVisible(true);
    }
}
