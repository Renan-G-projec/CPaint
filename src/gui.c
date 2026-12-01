// Ad Maiorem Dei Gloriam!
#include "nvdialog.h"
#include "gui.h"
#include "raygui.h"

GuiData gui_init(Color *current_color, Canvas *current_canvas)
{
    GuiData d;

    d.current_color = current_color;
    d.current_canvas = current_canvas;

    d.is_picking_color = false;
    
    d.on_error = false;
    
    return d;
}

void gui_update(GuiData *data)
{
    if (data->is_picking_color)
    {
        GuiUnlock();
        DrawRectangle(0.0f, 0.0f, GetScreenWidth(), GetScreenHeight(), (Color){0, 0, 0, 100});
        
        Color current_color = *data->current_color;
        GuiColorPicker(GUI_COLOR_PICKER_RECT, "ColorPicker", data->current_color);
        bool color_changed =    current_color.r != data->current_color->r 
                             || current_color.b != data->current_color->b
                             || current_color.g != data->current_color->g
                             || current_color.a != data->current_color->a;
    
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && !color_changed) data->is_picking_color = false;
    
        GuiLock();
    }

    if (GuiButton(GUI_CHANGE_COLOR_BUTTON_RECT, "Change Color"))
    {
        data->is_picking_color = true;
    }
    
    if (GuiButton(GUI_SAVE_BUTTON_RECT, "Save File"))
    {
        if (data->current_canvas->is_first_save)
        {

            
            NvdFileDialog *file_dialog = nvd_save_file_dialog_new("Save File", "MyDrawing.png");
            if (!file_dialog)
            {
                printf("Error: Could not open file dialog. %s\n", NVD_CSTR(nvd_stringify_error((nvd_get_error()))));
                GuiUnlock();
                return;
            }
            
            NvdDynamicString *file_to_save = nvd_get_file_location(file_dialog);
            if (file_to_save)
            {
                const char *file = NVD_CSTR(file_to_save);
                dynamic_string_set(&(data->current_canvas->filename), file);
                data->current_canvas->is_first_save = !canvas_save(data->current_canvas, file);
            }

            nvd_free_object(file_dialog);
        }
        else
        {
            const char *file = dynamic_string_get_cstr(&(data->current_canvas->filename));
            if (canvas_save(data->current_canvas, file))
            {
                printf("Successifuly saved canvas %s\n", file);
            }
            else
            {
                printf("Could not export canvas %s\n", file);
            }
        }
    }

    if (GuiButton(GUI_OPEN_BUTTON_RECT, "Open File"))
    {
        NvdFileDialog *dialog = nvd_open_file_dialog_new("Open File", ".png");
        if (!dialog)
        {
            printf("Error: Could not open the file dialog: %s\n", NVD_CSTR(nvd_stringify_error((nvd_get_error()))));
            GuiUnlock();
            return;
        }

        NvdDynamicString *file_to_save = nvd_get_file_location(dialog);
        if (file_to_save)
        {
            printf("Tryed opening file: %s\n", NVD_CSTR(file_to_save));
            canvas_load(data->current_canvas, NVD_CSTR(file_to_save));
        }

        nvd_free_object(dialog);
    }
    GuiUnlock();
}
