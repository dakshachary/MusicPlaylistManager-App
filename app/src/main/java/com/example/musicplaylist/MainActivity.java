package com.example.musicplaylist;

import android.os.Bundle;
import android.content.Intent;
import android.view.View;
import android.widget.*;
import androidx.appcompat.app.AppCompatActivity;

public class MainActivity extends AppCompatActivity {

    static { System.loadLibrary("musicplaylist"); }

    // JNI declarations
    public native String nativeAddSong(String title, String artist, int duration);
    public native String nativeRemoveSong(String title);
    public native String nativeListSongs();

    // UI
    private EditText etTitle, etArtist, etDuration, etRemove;
    private TextView tvOutput;

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        setContentView(R.layout.activity_main);

        etTitle    = findViewById(R.id.etTitle);
        etArtist   = findViewById(R.id.etArtist);
        etDuration = findViewById(R.id.etDuration);
        etRemove   = findViewById(R.id.etRemove);
        tvOutput   = findViewById(R.id.tvOutput);

        findViewById(R.id.btnAdd).setOnClickListener(v -> {
            String title  = etTitle.getText().toString().trim();
            String artist = etArtist.getText().toString().trim();
            String durStr = etDuration.getText().toString().trim();
            if (title.isEmpty() || artist.isEmpty() || durStr.isEmpty()) {
                tvOutput.setText("⚠️ Fill all fields.");
                return;
            }
            int dur = Integer.parseInt(durStr);
            tvOutput.setText(nativeAddSong(title, artist, dur));
        });

        findViewById(R.id.btnRemove).setOnClickListener(v -> {
            String title = etRemove.getText().toString().trim();
            if (title.isEmpty()) { tvOutput.setText("⚠️ Enter song title."); return; }
            tvOutput.setText(nativeRemoveSong(title));
        });

        findViewById(R.id.btnList).setOnClickListener(v ->
                tvOutput.setText(nativeListSongs())
        );
        findViewById(R.id.btnUML).setOnClickListener(v -> {
            startActivity(new Intent(this, UMLActivity.class));
        });
    }
}