import javax.swing.*;
import java.awt.*;

public class Cell extends JButton {


    private int row_value;
    private int column_value;

    ///Directions in order of the indexs 0 - vertical, 1- forward-slash, 2- horizontal, 3- backward-slash,

    public int[] paths = {1,1,1,1};
    public int getPath_lengths_value(int i) {
        return paths[i];
    }
    public void setPath_lengths_value(int index, int length) {
        paths[index] = length;
    }

    public Cell(int row, int col) {
         row_value = row;
         column_value = col;


    }
    public int getRow_value() {
        return row_value;
    }
    public int getColumn_value() {
        return column_value;
    }

    private Color_list Color_status = Color_list.Empty;

    public Color_list getColor_status() {
        return Color_status;
    }

    public void setColor_status(Color_list option) {
        if (Color_status == Color_list.Empty && option != Color_list.Empty) {
            Color_status = option;
            if (Color_status == Color_list.Red) {
                setBackground(Color.red);
            } else {
                setBackground(Color.blue);
            }
        }
    }

    public void reset_color(){
        Color_status = Color_list.Empty;
    }
    public void reset_paths(){
        paths[0] = 1;
        paths[1] = 1;
        paths[2] = 1;
        paths[3] = 1;
    }







}