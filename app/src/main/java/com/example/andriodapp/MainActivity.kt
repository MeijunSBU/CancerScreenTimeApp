package com.example.andriodapp

import android.os.Bundle
import android.view.View
import android.widget.*
import androidx.appcompat.app.AppCompatActivity
import com.github.mikephil.charting.charts.LineChart
import com.github.mikephil.charting.data.*
import java.io.File
import java.io.FileOutputStream

class MainActivity : AppCompatActivity() {

    companion object {
        init {
            System.loadLibrary("native-lib")
        }
    }

    external fun calculateScreeningNative(
        cancerSite: Int,
        cancerRisk: Int,
        gender: Int,
        currentAge: Double,
        incidenceProbability: Double,
        lifeTablePath: String
    ): DoubleArray

    external fun getLeadTimeX(): DoubleArray
    external fun getLeadTimeY(): DoubleArray

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        setContentView(R.layout.activity_main)

        val spinnerCancerSite: Spinner = findViewById(R.id.spinnerCancerSite)
        val seekBarRisk: SeekBar = findViewById(R.id.seekBarRisk)
        val textRiskValue: TextView = findViewById(R.id.textRiskValue)
        val radioGroupGender: RadioGroup = findViewById(R.id.radioGroupGender)
        val editTextAge: EditText = findViewById(R.id.editTextAge)
        val editTextProbability: EditText = findViewById(R.id.editTextProbability)
        val buttonCalculate: Button = findViewById(R.id.buttonCalculate)

        val textFirstExamAge: TextView = findViewById(R.id.textFirstExamAge)
        val textOverdiagnosis: TextView = findViewById(R.id.textOverdiagnosis)
        val textMedianLeadTime: TextView = findViewById(R.id.textMedianLeadTime)
        val textModeLeadTime: TextView = findViewById(R.id.textModeLeadTime)
        val textLifetimeRisk: TextView = findViewById(R.id.textLifetimeRisk)
        val chart: LineChart = findViewById(R.id.leadTimeChart)

        spinnerCancerSite.adapter = ArrayAdapter.createFromResource(
            this, R.array.cancer_site_array, android.R.layout.simple_spinner_item
        ).apply { setDropDownViewResource(android.R.layout.simple_spinner_dropdown_item) }

        spinnerCancerSite.onItemSelectedListener = object : AdapterView.OnItemSelectedListener {
            override fun onItemSelected(parent: AdapterView<*>, view: View?, position: Int, id: Long) {
                if (position == 0) { // Breast Cancer
                    radioGroupGender.check(R.id.radioFemale)
                    findViewById<RadioButton>(R.id.radioMale).isEnabled = false
                    findViewById<RadioButton>(R.id.radioFemale).isEnabled = true
                } else { // Lung Cancer
                    findViewById<RadioButton>(R.id.radioMale).isEnabled = true
                    findViewById<RadioButton>(R.id.radioFemale).isEnabled = true
                }
            }
            override fun onNothingSelected(parent: AdapterView<*>) {}
        }

        seekBarRisk.setOnSeekBarChangeListener(object : SeekBar.OnSeekBarChangeListener {
            override fun onProgressChanged(seekBar: SeekBar?, progress: Int, fromUser: Boolean) {
                textRiskValue.text = getString(R.string.risk_level, progress + 1)
            }
            override fun onStartTrackingTouch(seekBar: SeekBar?) {}
            override fun onStopTrackingTouch(seekBar: SeekBar?) {}
        })

        buttonCalculate.setOnClickListener {
            val cancerSite = spinnerCancerSite.selectedItemPosition
            val cancerRisk = seekBarRisk.progress + 1
            var gender = when (radioGroupGender.checkedRadioButtonId) {
                R.id.radioMale -> 0
                R.id.radioFemale -> 1
                else -> 1
            }
            // Enforce: breast cancer must be female
            if (cancerSite == 0) gender = 1

            val currentAge = editTextAge.text.toString().toDoubleOrNull() ?: 45.0
            val incidenceProbability = editTextProbability.text.toString().toDoubleOrNull() ?: 0.15

            val assetName = "ActuarialLifeTable.txt"
            val file = File(filesDir, assetName)
            // Copy asset if not exists
            if (!file.exists()) {
                assets.open(assetName).copyTo(FileOutputStream(file))
            }
            val arr = calculateScreeningNative(
                cancerSite, cancerRisk, gender, currentAge, incidenceProbability, file.absolutePath
            )
            val result = ScreeningResult(arr)
            textFirstExamAge.text = getString(R.string.first_exam_age, result.firstExamAge)
            textOverdiagnosis.text = getString(R.string.overdiagnosis_probability, result.overdiagnosisProbability)
            textMedianLeadTime.text = getString(R.string.median_lead_time, result.medianLeadTime)
            textModeLeadTime.text = getString(R.string.mode_lead_time, result.modeLeadTime)
            textLifetimeRisk.text = getString(R.string.risk_of_cancer, result.lifetimeRisk)

            // --- Chart ---
            val xVals = getLeadTimeX()
            val yVals = getLeadTimeY()
            val entries = xVals.zip(yVals).map { (x, y) -> Entry(x.toFloat(), y.toFloat()) }
            val dataSet = LineDataSet(entries, getString(R.string.lead_time_pdf)).apply {
                color = getColor(android.R.color.holo_blue_dark)
                setDrawCircles(false)
                lineWidth = 2f
            }
            chart.data = LineData(dataSet)
            chart.xAxis.position = com.github.mikephil.charting.components.XAxis.XAxisPosition.BOTTOM
            chart.axisRight.isEnabled = false
            chart.description.text = ""
            chart.invalidate()
        }
    }
}