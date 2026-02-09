import java.util.Vector;

public class paths {
    boolean there_is_a_path = false;
    //Directions in order of the indexs 0 - vertical, 1- forward-slash, 2- horizontal, 3- backward-slash,

    public int getPath_lengths_value(int i) {
        return path_lengths[i];
    }

    public void setPath_length_value(int new_data, int index) {
        path_lengths[index] = new_data;
    }

    public int[] path_lengths = {1,1,1,1};



}
