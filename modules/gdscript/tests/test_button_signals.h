/**************************************************************************/
/*  test_button_signals.h                                                 */
/**************************************************************************/
/*                         This file is part of:                          */
/*                             GODOT ENGINE                               */
/*                        https://godotengine.org                         */
/**************************************************************************/
/* Copyright (c) 2014-present Godot Engine contributors (see AUTHORS.md). */
/* Copyright (c) 2007-2014 Juan Linietsky, Ariel Manzur.                  */
/*                                                                        */
/* Permission is hereby granted, free of charge, to any person obtaining  */
/* a copy of this software and associated documentation files (the        */
/* "Software"), to deal in the Software without restriction, including    */
/* without limitation the rights to use, copy, modify, merge, publish,    */
/* distribute, sublicense, and/or sell copies of the Software, and to     */
/* permit persons to whom the Software is furnished to do so, subject to  */
/* the following conditions:                                              */
/*                                                                        */
/* The above copyright notice and this permission notice shall be         */
/* included in all copies or substantial portions of the Software.       */
/*                                                                        */
/* THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,        */
/* EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF     */
/* MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. */
/* IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY   */
/* CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT,   */
/* TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE      */
/* SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.                 */
/**************************************************************************/

#pragma once

#include "../gdscript.h"

#include "scene/gui/texture_button.h"
#include "tests/test_macros.h"

namespace GDScriptTests {

TEST_CASE("[SceneTree][Modules][GDScript] BaseButton signal handlers may drop trailing arguments") {
	GDScriptLanguage::get_singleton()->init();
	Ref<GDScript> script;
	script.instantiate();
	script->set_source_code(R"GD(
extends RefCounted

var calls := []

func run(b: BaseButton) -> void:
	b.pressed.connect(func (): calls.push_back("no args"))
	b.pressed.connect(func (index): calls.push_back("index %s" % index))
	b.pressed.connect(func (index, event): calls.push_back("index %s event %s" % [index, event]))

	b.pressed.emit()
	b.pressed.emit(MOUSE_BUTTON_RIGHT)
	b.pressed.emit(MOUSE_BUTTON_LEFT, null)

	b.toggled.emit(true)
)GD");
	ERR_PRINT_OFF;
	const Error error = script->reload();
	ERR_PRINT_ON;
	REQUIRE(error == OK);

	TextureButton *button = memnew(TextureButton);
	Ref<RefCounted> runner;
	runner.instantiate();
	runner->set_script(script);
	runner->call("run", button);

	const Array expected = {
		"no args", "index 0", "index 0 event <null>",
		"no args", "index 2", "index 2 event <null>",
		"no args", "index 1", "index 1 event <null>"
	};
	CHECK(Array(runner->get("calls")) == expected);

	memdelete(button);
}

} // namespace GDScriptTests
