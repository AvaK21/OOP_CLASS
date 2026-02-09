import javax.swing.JFrame;

public class Gui extends JFrame {


    public Gui(){
        setSize(700,600);
        setTitle("Connect 4");
        setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE);
        GameBoard board = new GameBoard();
        add(board);
        setVisible(true);
    }
    public static void main(String[] args) {
        Gui game = new Gui();

    }
}