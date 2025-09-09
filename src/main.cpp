#include <gtk/gtk.h>
#include <gst/gst.h>

extern "C" {
#include <gtk/gtk.h>
#include <gst/gst.h>
}


static GstElement *playbin = NULL;
static GtkWidget *video_widget = NULL;
static GtkWidget *main_window = NULL;
static GtkWidget *url_entry = NULL;

static gboolean bus_cb(GstBus *bus, GstMessage *msg, gpointer user_data) {
    GError *err;
    gchar *debug_info;

    switch (GST_MESSAGE_TYPE(msg)) {
        case GST_MESSAGE_ERROR:
            gst_message_parse_error(msg, &err, &debug_info);
            {
                GtkWidget *dialog = gtk_message_dialog_new(GTK_WINDOW(main_window),
                    GTK_DIALOG_MODAL, GTK_MESSAGE_ERROR, GTK_BUTTONS_OK,
                    "Error received from element %s: %s",
                    GST_OBJECT_NAME(msg->src), err->message);
                gtk_dialog_run(GTK_DIALOG(dialog));
                gtk_widget_destroy(dialog);
            }
            g_error_free(err);
            g_free(debug_info);
            gst_element_set_state(playbin, GST_STATE_NULL);
            break;
        case GST_MESSAGE_EOS:
            g_print("End of stream\n");
            gst_element_set_state(playbin, GST_STATE_NULL);
            break;
        default:
            break;
    }
    return TRUE;
}

static void on_play_clicked(GtkButton *button, gpointer user_data) {
    const gchar *url = gtk_entry_get_text(GTK_ENTRY(url_entry));

    if (!g_str_has_prefix(url, "rtsp://") && !g_str_has_prefix(url, "rtsps://")) {
        GtkWidget *dialog = gtk_message_dialog_new(GTK_WINDOW(main_window),
            GTK_DIALOG_MODAL, GTK_MESSAGE_WARNING, GTK_BUTTONS_OK,
            "Invalid URL: must start with rtsp:// or rtsps://");
        gtk_dialog_run(GTK_DIALOG(dialog));
        gtk_widget_destroy(dialog);
        return;
    }

    g_object_set(playbin, "uri", url, NULL);
    gst_element_set_state(playbin, GST_STATE_PLAYING);
}

static void on_stop_clicked(GtkButton *button, gpointer user_data) {
    gst_element_set_state(playbin, GST_STATE_READY);
}

int main(int argc, char *argv[]) {
    gtk_init(&argc, &argv);
    gst_init(&argc, &argv);

    // Load UI từ Glade
    GtkBuilder *builder = gtk_builder_new_from_file("ui/main.glade");
    main_window = GTK_WIDGET(gtk_builder_get_object(builder, "main_window"));
    url_entry = GTK_WIDGET(gtk_builder_get_object(builder, "url_entry"));
    GtkWidget *play_button = GTK_WIDGET(gtk_builder_get_object(builder, "play_button"));
    GtkWidget *stop_button = GTK_WIDGET(gtk_builder_get_object(builder, "stop_button"));
    GtkWidget *video_box = GTK_WIDGET(gtk_builder_get_object(builder, "video_box"));

    // GStreamer pipeline
    playbin = gst_element_factory_make("playbin", "playbin");
    GstElement *sink = gst_element_factory_make("gtksink", "gtksink");
    g_object_set(playbin, "video-sink", sink, NULL);

    // Lấy widget GTK từ gtksink và nhúng vào video_box
    g_object_get(sink, "widget", &video_widget, NULL);
    gtk_box_pack_start(GTK_BOX(video_box), video_widget, TRUE, TRUE, 0);
    gtk_widget_show(video_widget);

    // Kết nối signal
    g_signal_connect(main_window, "destroy", G_CALLBACK(gtk_main_quit), NULL);
    g_signal_connect(play_button, "clicked", G_CALLBACK(on_play_clicked), NULL);
    g_signal_connect(stop_button, "clicked", G_CALLBACK(on_stop_clicked), NULL);

    // Bus watch để xử lý lỗi / EOS
    GstBus *bus = gst_element_get_bus(playbin);
    gst_bus_add_watch(bus, bus_cb, NULL);
    gst_object_unref(bus);

    gtk_widget_show_all(main_window);

    gtk_main();

    gst_element_set_state(playbin, GST_STATE_NULL);
    gst_object_unref(playbin);

    return 0;
}
