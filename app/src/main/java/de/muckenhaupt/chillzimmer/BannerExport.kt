package de.muckenhaupt.chillzimmer

import android.content.Context
import android.content.Intent
import android.graphics.Bitmap
import android.graphics.Canvas
import android.graphics.drawable.Drawable
import android.util.Log
import java.io.File

/**
 * Legt die Kachelbilder der installierten Apps als PNG ab
 * (Android/data/de.muckenhaupt.chillzimmer/files/kacheln/<paket>.png),
 * damit die Fernbedienung in Home Assistant dieselben Bilder zeigen kann.
 */
object BannerExport {

    fun run(ctx: Context) {
        Thread {
            try {
                val dir = File(ctx.getExternalFilesDir(null) ?: return@Thread, "kacheln")
                dir.mkdirs()
                val pm = ctx.packageManager
                val seen = HashSet<String>()
                for (cat in listOf("android.intent.category.LEANBACK_LAUNCHER", Intent.CATEGORY_LAUNCHER)) {
                    for (ri in pm.queryIntentActivities(Intent(Intent.ACTION_MAIN).addCategory(cat), 0)) {
                        val ai = ri.activityInfo
                        if (!seen.add(ai.packageName)) continue
                        try {
                            val ban = ai.loadBanner(pm) ?: pm.getApplicationBanner(ai.applicationInfo)
                            if (ban != null) save(ban, 480, 270, File(dir, ai.packageName + ".png"))
                            save(ri.loadIcon(pm), 192, 192, File(dir, ai.packageName + ".icon.png"))
                        } catch (e: Exception) {
                            Log.w(HomeWatcher.TAG, "chillzimmer: Kachel ${ai.packageName}", e)
                        }
                    }
                }
            } catch (e: Exception) {
                Log.w(HomeWatcher.TAG, "chillzimmer: Kachel-Export", e)
            }
        }.start()
    }

    private fun save(d: Drawable, w: Int, h: Int, f: File) {
        val bmp = Bitmap.createBitmap(w, h, Bitmap.Config.ARGB_8888)
        d.setBounds(0, 0, w, h)
        d.draw(Canvas(bmp))
        f.outputStream().use { bmp.compress(Bitmap.CompressFormat.PNG, 100, it) }
        bmp.recycle()
    }
}
