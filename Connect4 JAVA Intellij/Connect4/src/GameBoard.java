import javax.swing.*;
import java.awt.*;
import java.awt.event.MouseAdapter;
import java.awt.event.MouseEvent;

public class GameBoard extends JPanel {
    private final int ROWS = 6;
    private final int COLS = 7;
    private Cell[][] board = new Cell[ROWS][COLS]; // 9 references are made
    Color_list current_player = Color_list.Red;

    public GameBoard() {
        setLayout(new GridLayout(ROWS, COLS));

        for (int row = 0; row < ROWS; row++) {
            for (int col = 0; col < COLS; col++) {
                Cell Connect_4_cell = new Cell(row, col);
                board[row][col] = Connect_4_cell;




                Connect_4_cell.addMouseListener(new MouseAdapter() {
                    boolean win = false;
                    boolean tie = false;


                    @Override
                    public void mouseClicked(MouseEvent e) {
                        Cell connect_4_cell = (Cell) e.getComponent();
                        if (connect_4_cell.getRow_value() == 0 && connect_4_cell.getColor_status() == Color_list.Empty) {
                            Cell changed_cell = Drop_chip(connect_4_cell);
                            /*boolean win = false;
                            boolean tie = false;*/

                            //Will loop through the directions till complete or a win path is found

                            for(int i = 0 ; i <4 && !win; i++) {
                                win = check_for_win(changed_cell,direction.values()[i]);
                            }

                            if(win){
                                infoBox(changed_cell.getColor_status() +" Won!!!", "END OF GAME");
                                clear_board();

                            } else {
                                tie = check_for_tie();
                                if (tie) {
                                    infoBox("Tie, Good Game!", "END OF GAME");
                                    clear_board();
                                }
                            }
                        }
                    }
                });


                add(Connect_4_cell);

            }
        }


    }

    public Cell Drop_chip(Cell chip) {
        boolean first_empty = false;
        Cell changing_cell = null;
        int column = chip.getColumn_value();
        for (int row = ROWS - 1; row >= 0 && !first_empty; row--) {
            if (board[row][column].getColor_status() == Color_list.Empty) {
                first_empty = true;
                changing_cell = board[row][column];

                changing_cell.setColor_status(current_player);
                if (current_player == Color_list.Red) {
                    current_player = Color_list.Blue;
                } else {
                    current_player = Color_list.Red;
                }
            }
        }
        return changing_cell;
    }



    public boolean check_for_win(Cell chip, direction direction) {
        boolean win = false;
        int row = chip.getRow_value();
        int column = chip.getColumn_value();
        int new_path_size;
        switch (direction) {
            case Vertical:
                if (row != ROWS - 1) {
                    if (board[row + 1][column].getColor_status() == chip.getColor_status()) {
                        Cell matching_chip = board[row + 1][column];

                        chip.paths[0] = matching_chip.paths[0] +1;
                    }
                }
                if(chip.getPath_lengths_value(0) >= 4){
                    win = true;
                }
                break;
            case Forward_Slash: // need to check down left and up right    TEST
                // if in a border left/down oor   up/right
                //middle one direction middle other direction,   middle both directions



                if ((row != ROWS - 1 && column != 0 )&&(row !=0 && column != COLS - 1)) {   // middle
                    Cell down_left_chip = board[row+1][column-1];
                    Cell up_right_chip = board[row-1][column+1];
                    if (board[row+1][column-1].getColor_status() == chip.getColor_status()
                            && board[row-1][column+1].getColor_status() == chip.getColor_status()) {

                        if(down_left_chip.paths[1] +up_right_chip.paths[1] + chip.paths[1] >= 4){
                            win = true;
                        }else {
                            new_path_size = down_left_chip.paths[1] +up_right_chip.paths[1] + chip.paths[0];
                            down_left_chip.paths[1] = new_path_size;
                            up_right_chip.paths[1] = new_path_size;
                            chip.paths[1] = new_path_size;
                        }
                    } else if ( board[row+1][column-1].getColor_status() == chip.getColor_status()){
                        new_path_size = chip.paths[1] +down_left_chip.paths[1];
                        if(new_path_size >= 4) {
                            win = true;
                        } else {

                            for (int i = 0; i < new_path_size; i++) {
                                board[row + i][column - i].paths[1] = new_path_size;
                            }
                        }
                    } else if(board[row-1][column+1].getColor_status() == chip.getColor_status()){
                        new_path_size = chip.paths[1] +up_right_chip.paths[1];
                        if(new_path_size >= 4) {
                            win = true;
                        } else {
                            for (int i = 0; i < new_path_size; i++) {
                                board[row - i][column + i].paths[1] = new_path_size;
                            }
                        }
                    }


                } else if (row != ROWS - 1 && column != 0 && !win){ // check down_left direction

                    if(board[row+1][column-1].getColor_status() == chip.getColor_status()){
                        Cell down_left_chip = board[row+1][column-1];
                        if(chip.paths[1] +down_left_chip.paths[1] >= 4){
                            win = true;
                        }else{
                            new_path_size = chip.paths[1] +down_left_chip.paths[1];
                            for(int i = 0; i < new_path_size; i++){
                                board[row + i][column- i].paths[1] = new_path_size;
                            }
                        }
                    }
// Count upward to
                } else if(row !=0 && column != COLS - 1 && !win){ // check up right direction
                    if(board[row - 1][column + 1].getColor_status() == chip.getColor_status()){

                        Cell up_right_chip = board[row-1][column+1];
                        if(chip.paths[1] +up_right_chip.paths[1] >= 4){
                            win = true;
                        }else{
                            new_path_size = chip.paths[1] +up_right_chip.paths[1];
                            for(int i = 0; i < new_path_size; i++){
                                board[row - i][column + i].paths[1] = new_path_size;
                            }
                        }
                    }
                }
                break;
                case Horizontal: // on left edge, right edge, in middle (both sides one for each side

                    if(column !=0 && column != COLS - 1){
                        Cell left_chip = board[row][column-1];
                        Cell right_chip = board[row][column+1];
                        if(left_chip.getColor_status() == chip.getColor_status()
                        && right_chip.getColor_status() == chip.getColor_status()){
                            new_path_size = left_chip.paths[2] + right_chip.paths[2] + chip.paths[2];
                            if(new_path_size >= 4){
                                win = true;
                            } else {
                                left_chip.paths[2] = new_path_size;
                                right_chip.paths[2] = new_path_size;
                                chip.paths[2] = new_path_size;
                            }
                        } else if(left_chip.getColor_status() == chip.getColor_status()){
                            new_path_size = left_chip.paths[2] + right_chip.paths[2];
                            if(new_path_size >= 4){
                                win = true;
                            } else {
                                for(int i = 0; i < new_path_size; i++){
                                    board[row][column - i].paths[2] = new_path_size;
                                }
                            }
                        } else if (right_chip.getColor_status() == chip.getColor_status()){
                            new_path_size = right_chip.paths[2] + chip.paths[2];
                            if(new_path_size >= 4){
                                win = true;
                            } else {
                                for(int i = 0; i < new_path_size; i++){
                                    board[row][column + i].paths[2] = new_path_size;
                                }
                            }
                        }
                    } else if (column == 0){ // is on left edge of the board
                        Cell right_chip = board[row][column+1];
                        if(right_chip.getColor_status() == chip.getColor_status()){
                            new_path_size = right_chip.paths[2] + chip.paths[2];
                            if(new_path_size >= 4){
                                win = true;
                            } else {
                                for(int i = 0; i < new_path_size; i++){
                                    board[row][column + i].paths[2] = new_path_size;
                                }
                            }
                        }
                    } else if (column == COLS - 1){ // on the right edge of the board
                        Cell left_chip = board[row][column -1];
                        if(left_chip.getColor_status() == chip.getColor_status()){
                            new_path_size = left_chip.paths[2] + chip.paths[2];
                            if(new_path_size >= 4){
                                win = true;
                            } else {
                                for(int i = 0; i < new_path_size; i++){
                                    board[row][column - i].paths[2] = new_path_size;
                                }
                            }
                        }
                    }

                    break;
                    default: //Backward-slash
                        // middle up_left and down_right, left_up, down_right,    left_up only, down_right only

                        if((row != ROWS - 1 && column != COLS - 1 )&&(row !=0 && column != 0)){
                            Cell up_left = board[row-1][column -1];
                            Cell down_right = board[row+1][column+1];
                            if(up_left.getColor_status() == chip.getColor_status()
                            && down_right.getColor_status() == chip.getColor_status()){
                                new_path_size = up_left.paths[3] + down_right.paths[3] + chip.paths[3];
                                if(new_path_size >= 4){
                                    win = true;
                                } else {
                                    up_left.paths[3] = new_path_size;
                                    down_right.paths[3] = new_path_size;
                                    chip.paths[3] = new_path_size;
                                }
                            } else if(up_left.getColor_status() == chip.getColor_status()){
                                new_path_size = up_left.paths[3] + chip.paths[3];
                                if(new_path_size >= 4){
                                    win = true;
                                } else {
                                    for(int i = 0; i < new_path_size; i++){
                                        board[row -i][column - i].paths[3] = new_path_size;
                                    }
                                }
                            } else if(down_right.getColor_status() == chip.getColor_status()){
                                new_path_size = down_right.paths[3] + chip.paths[3];
                                if(new_path_size >= 4){
                                    win = true;
                                } else {
                                    for(int i = 0; i < new_path_size; i++){
                                        board[row+i][column + i].paths[3] = new_path_size;
                                    }
                                }
                            }
                        } else if (row != ROWS - 1 && column != COLS - 1 ){
                            Cell down_right = board[row+1][column+1];
                            if(down_right.getColor_status() == chip.getColor_status()){
                                new_path_size = down_right.paths[3] + chip.paths[3];
                                if(new_path_size >= 4){
                                    win = true;
                                } else {
                                    for(int i = 0; i < new_path_size; i++){
                                        board[row +i][column + i].paths[3] = new_path_size;
                                    }
                                }
                            }

                        } else if (row !=0 && column != 0){
                            Cell up_left = board[row-1][column-1];
                            if(up_left.getColor_status() == chip.getColor_status()){
                                new_path_size = up_left.paths[3] + chip.paths[3];
                                if(new_path_size >= 4){
                                    win = true;
                                } else {
                                    for(int i = 0; i < new_path_size; i++){
                                        board[row - i][column - i].paths[3] = new_path_size;
                                    }
                                }
                            }
                        }
                        break;

        }
        return win;
        //public void check_for_vaid_path(direction direction){}
    }

    public static void infoBox(String infoMessage, String titleBar)
    {
        JOptionPane.showMessageDialog(null, infoMessage, "InfoBox: " + titleBar, JOptionPane.INFORMATION_MESSAGE);
    }

    public boolean check_for_tie (){
        boolean space_left = false;
        boolean tie = false;
        for(int i = 0 ; i < COLS && !space_left; i++ ) {
            if(board[0][i].getColor_status() == Color_list.Empty) {
                space_left = true;
            }
        }
        tie = !space_left;
        return tie;
    }

    public void clear_board(){
        for(int i = 0; i < ROWS; i++){
            for(int j = 0; j < COLS; j++) {



                board[i][j].reset_color();
                board[i][j].reset_paths();
                board[i][j].setBackground(Color.gray);



            }
        }
    }
}