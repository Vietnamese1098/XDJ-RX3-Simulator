package com.pioneer.xdjrx3

import android.app.Activity
import android.os.Bundle
import android.graphics.Color
import android.view.Gravity
import android.widget.Button
import android.widget.LinearLayout
import android.widget.TextView

class MainActivity : Activity() {

    private lateinit var status: TextView

    external fun nativeStartAudio(): Boolean
    external fun nativeStopAudio()
    external fun nativeIsAudioRunning(): Boolean

    companion object {
        init {
            System.loadLibrary("xdj_audio")
        }
    }

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)

        window.statusBarColor = Color.BLACK
        window.navigationBarColor = Color.BLACK

        val layout = LinearLayout(this).apply {
            orientation = LinearLayout.VERTICAL
            gravity = Gravity.CENTER
            setBackgroundColor(Color.rgb(18, 18, 18))
            setPadding(32, 24, 32, 24)
        }

        val title = TextView(this).apply {
            text = "PIONEER XDJ-RX3 SIMULATOR"
            textSize = 24f
            setTextColor(Color.WHITE)
            gravity = Gravity.CENTER
        }

        status = TextView(this).apply {
            text = "Audio Engine: STOPPED"
            textSize = 18f
            setTextColor(Color.LTGRAY)
            gravity = Gravity.CENTER
            setPadding(0, 32, 0, 32)
        }

        val startButton = Button(this).apply {
            text = "START AUDIO TEST"
            setOnClickListener {
                val success = nativeStartAudio()
                status.text = if (success && nativeIsAudioRunning()) {
                    "Audio Engine: RUNNING | 440 Hz"
                } else {
                    "Audio Engine: START FAILED"
                }
            }
        }

        val stopButton = Button(this).apply {
            text = "STOP AUDIO"
            setOnClickListener {
                nativeStopAudio()
                status.text = "Audio Engine: STOPPED"
            }
        }

        layout.addView(title)
        layout.addView(status)
        layout.addView(startButton)
        layout.addView(stopButton)

        setContentView(layout)
    }

    override fun onDestroy() {
        nativeStopAudio()
        super.onDestroy()
    }
}
